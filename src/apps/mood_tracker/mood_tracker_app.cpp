
#include "mood_tracker_app.h"

#include <atomic>
#include <cstddef>
#include <cstdint>

#include "app_log.h"
#include "canvas.h"

#include "esp_timer.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "mood_tracker_pages.h"
#include "mood_tracker_state.h"
#include "mood_tracker_storage.h"

#include "sticky_app_lifecycle.h"
#include "sticky_display.h"
#include "sticky_rtc.h"
#include "sticky_touch.h"

namespace {

// ======================================================
// APPLICATION CONFIGURATION
// ======================================================

constexpr char kTag[] =
    "mood_tracker_app";

constexpr uint32_t kTaskStackSize =
    6144U;

constexpr UBaseType_t kTaskPriority =
    3U;

constexpr TickType_t kPollInterval =
    pdMS_TO_TICKS(50);

constexpr uint32_t kSleepTimeoutMs =
    5U * 60U * 1000U;

// Check the calendar once per minute while active.
// Also check immediately before saving and on resume.

constexpr int64_t kDateCheckIntervalUs =
    60LL * 1000LL * 1000LL;

// Periodically use a full monochrome refresh
// to reduce accumulated e-ink ghosting.

constexpr unsigned kMaximumPartialRefreshes =
    10U;

// ======================================================
// APPLICATION GLOBAL STATE
// ======================================================

Canvas *s_canvas = nullptr;

TaskHandle_t s_app_task = nullptr;

StickyAppLifecycle s_lifecycle = {};

MoodTrackerState s_state = {};

MoodTrackerHistory s_history = {};

bool s_storage_ready = false;

std::atomic<bool> s_has_unsaved_changes{false};

std::atomic<bool> s_return_to_today_requested{false};

std::atomic<bool> s_launcher_requested{false};

int64_t s_next_date_check_us = 0;

unsigned s_partial_refresh_count = 0U;

// ======================================================
// POWER STATE SYNCHRONIZATION
// ======================================================

void synchronize_power_state()
{
    s_has_unsaved_changes.store(
        s_state.has_unsaved_changes);
}

// ======================================================
// READ CURRENT CALENDAR DATE FROM RTC
// ======================================================

uint32_t read_current_date()
{
    if (!sticky_rtc_is_ready()) {

        return 0U;
    }

    StickyRtcDateTime date_time = {};

    const esp_err_t result =
        sticky_rtc_read(date_time);

    if (result != ESP_OK) {

        STICKY_LOGW(
            kTag,
            "mood_tracker=rtc result=%s",
            esp_err_to_name(result));

        return 0U;
    }

    const uint32_t date_key =
        static_cast<uint32_t>(
            date_time.year) * 10000U +
        static_cast<uint32_t>(
            date_time.month) * 100U +
        static_cast<uint32_t>(
            date_time.day);

    if (!mood_tracker_is_valid_date(date_key)) {

        return 0U;
    }

    return date_key;
}

// ======================================================
// INITIALIZE A DAILY CHECK-IN
// ======================================================

void initialize_day(uint32_t date_key)
{
    const MoodEntry *existing_entry = nullptr;

    if (s_storage_ready &&
        mood_tracker_is_valid_date(date_key)) {

        existing_entry =
            mood_tracker_storage_find(
                s_history,
                date_key);
    }

    mood_tracker_state_initialize(
        s_state,
        date_key,
        existing_entry);

    if (!s_storage_ready) {

        mood_tracker_state_mark_storage_error(
            s_state);
    }

    synchronize_power_state();
}

// ======================================================
// LOAD PERSISTENT HISTORY
// ======================================================

bool load_history()
{
    const esp_err_t result =
        mood_tracker_storage_load(
            s_history);

    if (result != ESP_OK) {

        s_storage_ready = false;

        mood_tracker_state_mark_storage_error(
            s_state);

        STICKY_LOGE(
            kTag,
            "mood_tracker=storage action=load result=%s",
            esp_err_to_name(result));

        return false;
    }

    s_storage_ready = true;

    STICKY_LOGI(
        kTag,
        "mood_tracker=storage action=load records=%u result=ok",
        static_cast<unsigned>(
            s_history.count));

    return true;
}

// ======================================================
// DISPLAY REFRESH
// ======================================================

esp_err_t refresh_display(bool partial_refresh)
{
    if (!partial_refresh ||
        s_partial_refresh_count >=
            kMaximumPartialRefreshes) {

        s_partial_refresh_count = 0U;

        return sticky_display_refresh_monochrome();
    }

    const esp_err_t result =
        sticky_display_refresh_partial();

    if (result == ESP_OK) {

        ++s_partial_refresh_count;
    }

    return result;
}

// ======================================================
// RENDER CURRENT APPLICATION PAGE
// ======================================================

void render_page(bool partial_refresh)
{
    if (s_canvas == nullptr) {

        return;
    }

    s_canvas->set_rotation(
        CanvasRotation::Deg90CounterClockwise);

    mood_tracker_page_render(
        *s_canvas,
        s_state,
        s_history);

    const esp_err_t result =
        refresh_display(partial_refresh);

    if (result != ESP_OK) {

        STICKY_LOGE(
            kTag,
            "mood_tracker=display result=%s",
            esp_err_to_name(result));
    }
}

// ======================================================
// DAILY DATE ROLLOVER
// ======================================================

bool synchronize_date()
{
    const uint32_t current_date =
        read_current_date();

    if (current_date == 0U) {

        // Do not discard an existing draft
        // during temporary RTC failures.

        return false;
    }

    if (current_date ==
        s_state.today.date_key) {

        return false;
    }

    // Preserve unfinished entries if midnight passes.
    // The draft can still be saved using its original
    // calendar date.

    if (s_state.has_unsaved_changes &&
        mood_tracker_is_valid_date(
            s_state.today.date_key)) {

        return false;
    }

    // If the date was unavailable when the draft
    // was created, retain the user's selections.

    if (s_state.has_unsaved_changes &&
        !mood_tracker_is_valid_date(
            s_state.today.date_key)) {

        s_state.today.date_key =
            current_date;

        s_state.selected_year =
            static_cast<uint16_t>(
                current_date / 10000U);

        s_state.selected_month =
            static_cast<uint8_t>(
                (current_date / 100U) % 100U);

        synchronize_power_state();

        return true;
    }

    initialize_day(current_date);

    STICKY_LOGI(
        kTag,
        "mood_tracker=date action=initialize date=%u",
        static_cast<unsigned>(
            current_date));

    return true;
}

// ======================================================
// SAVE DAILY MOOD ENTRY
// ======================================================

bool save_daily_entry()
{
    // Never overwrite history if the original
    // storage data could not be loaded.

    if (!s_storage_ready) {

        if (!load_history()) {

            mood_tracker_state_mark_storage_error(
                s_state);

            return true;
        }

        // Storage recovered successfully.
        s_state.storage_error = false;
    }

    const uint32_t current_date =
        read_current_date();

    // Do not save an entry with an unverified date.

    if (current_date == 0U) {

        mood_tracker_state_mark_storage_error(
            s_state);

        STICKY_LOGW(
            kTag,
            "mood_tracker=save result=rtc_unavailable");

        return true;
    }

    // Recover a draft created when the RTC
    // was temporarily unavailable.

    if (!mood_tracker_is_valid_date(
            s_state.today.date_key)) {

        s_state.today.date_key =
            current_date;

        s_state.selected_year =
            static_cast<uint16_t>(
                current_date / 10000U);

        s_state.selected_month =
            static_cast<uint8_t>(
                (current_date / 100U) % 100U);
    }

    if (!mood_tracker_state_can_save(
            s_state)) {

        return false;
    }

    // A draft from yesterday is permitted.
    // A future-dated draft is not.

    if (s_state.today.date_key >
        current_date) {

        mood_tracker_state_mark_storage_error(
            s_state);

        return true;
    }

    const esp_err_t result =
        mood_tracker_storage_upsert(
            s_history,
            s_state.today);

    if (result != ESP_OK) {

        mood_tracker_state_mark_storage_error(
            s_state);

        synchronize_power_state();

        STICKY_LOGE(
            kTag,
            "mood_tracker=storage action=save result=%s",
            esp_err_to_name(result));

        return true;
    }

    mood_tracker_state_mark_saved(
        s_state);

    synchronize_power_state();

    // Do not log emotional or wellbeing values.

    STICKY_LOGI(
        kTag,
        "mood_tracker=storage action=save records=%u result=ok",
        static_cast<unsigned>(
            s_history.count));

    return true;
}

// ======================================================
// PAGE NAVIGATION
// ======================================================

bool navigate_to(MoodTrackerPage page)
{
    if (s_state.page == page) {

        return false;
    }

    mood_tracker_state_set_page(
        s_state,
        page);

    return true;
}

// ======================================================
// HISTORY MONTH NAVIGATION
// ======================================================

bool navigate_previous_month()
{
    return mood_tracker_state_previous_month(
        s_state);
}

bool navigate_next_month()
{
    const uint32_t current_date =
        read_current_date();

    if (!mood_tracker_is_valid_date(
            current_date)) {

        return false;
    }

    const uint32_t selected_month_key =
        static_cast<uint32_t>(
            s_state.selected_year) * 100U +
        s_state.selected_month;

    const uint32_t current_month_key =
        current_date / 100U;

    // Prevent navigation into future months.

    if (selected_month_key >=
        current_month_key) {

        return false;
    }

    return mood_tracker_state_next_month(
        s_state);
}

// ======================================================
// BACK BUTTON
// ======================================================

bool handle_back()
{
    if (s_state.page != MoodTrackerPage::Today) {

        return navigate_to(
            MoodTrackerPage::Today);
    }

    // Request the launcher from the global manager.
    // The application itself does not take ownership
    // of the launcher display.

    s_launcher_requested.store(true);

    return false;
}

// ======================================================
// HANDLE MOOD TRACKER USER ACTION
// ======================================================

bool handle_action(MoodTrackerAction action)
{
    if (action == MoodTrackerAction::None) {

        return false;
    }

    // ==================================================
    // MOOD
    // ==================================================

    MoodLevel mood =
        MoodLevel::NotRecorded;

    if (mood_tracker_action_mood(
            action,
            mood)) {

        const bool changed =
            mood_tracker_state_set_mood(
                s_state,
                mood);

        synchronize_power_state();

        return changed;
    }

    // ==================================================
    // PHYSICAL ENERGY
    // ==================================================

    EnergyLevel energy =
        EnergyLevel::NotRecorded;

    if (mood_tracker_action_energy(
            action,
            energy)) {

        const bool changed =
            mood_tracker_state_set_energy(
                s_state,
                energy);

        synchronize_power_state();

        return changed;
    }

    // ==================================================
    // MENTAL CLARITY
    // ==================================================

    MentalClarity clarity =
        MentalClarity::NotRecorded;

    if (mood_tracker_action_clarity(
            action,
            clarity)) {

        const bool changed =
            mood_tracker_state_set_mental_clarity(
                s_state,
                clarity);

        synchronize_power_state();

        return changed;
    }

    // ==================================================
    // INNER PEACE
    // ==================================================

    InnerPeace peace =
        InnerPeace::NotRecorded;

    if (mood_tracker_action_peace(
            action,
            peace)) {

        const bool changed =
            mood_tracker_state_set_inner_peace(
                s_state,
                peace);

        synchronize_power_state();

        return changed;
    }

    // ==================================================
    // SLEEP QUALITY
    // ==================================================

    SleepQuality quality =
        SleepQuality::NotRecorded;

    if (mood_tracker_action_sleep(
            action,
            quality)) {

        const bool changed =
            mood_tracker_state_set_sleep_quality(
                s_state,
                quality);

        synchronize_power_state();

        return changed;
    }

    // ==================================================
    // DAILY ACTIVITIES
    // ==================================================

    MoodActivity activity =
        MoodActivity::None;

    if (mood_tracker_action_activity(
            action,
            activity)) {

        const bool changed =
            mood_tracker_state_toggle_activity(
                s_state,
                activity);

        synchronize_power_state();

        return changed;
    }

    // ==================================================
    // STATISTICS PERIOD
    // ==================================================

    MoodTrackerPeriod period =
        MoodTrackerPeriod::Week;

    if (mood_tracker_action_period(
            action,
            period)) {

        if (s_state.period == period) {

            return false;
        }

        mood_tracker_state_set_period(
            s_state,
            period);

        return true;
    }

    // ==================================================
    // NAVIGATION AND PERSISTENCE
    // ==================================================

    switch (action) {

    case MoodTrackerAction::Back:

        return handle_back();

    case MoodTrackerAction::OpenToday:

        return navigate_to(
            MoodTrackerPage::Today);

    case MoodTrackerAction::OpenHolistic:

        return navigate_to(
            MoodTrackerPage::HolisticCheckIn);

    case MoodTrackerAction::OpenActivities:

        return navigate_to(
            MoodTrackerPage::Activities);

    case MoodTrackerAction::OpenHistory:

        return navigate_to(
            MoodTrackerPage::History);

    case MoodTrackerAction::OpenInsights:

        return navigate_to(
            MoodTrackerPage::Insights);

    case MoodTrackerAction::PreviousMonth:

        return navigate_previous_month();

    case MoodTrackerAction::NextMonth:

        return navigate_next_month();

    case MoodTrackerAction::Save:

        return save_daily_entry();

    default:

        return false;
    }
}

// ======================================================
// CONVERT TOUCH INPUT TO APPLICATION ACTION
// ======================================================

MoodTrackerAction action_for_press(
    const StickyTouchPress &press)
{
    if (s_canvas == nullptr) {

        return MoodTrackerAction::None;
    }

    int logical_x = 0;
    int logical_y = 0;

    s_canvas->physical_to_logical(
        press.x,
        press.y,
        logical_x,
        logical_y);

    return mood_tracker_page_action_at(
        s_state.page,
        logical_x,
        logical_y);
}

// ======================================================
// HANDLE TOUCH INPUT
// ======================================================

bool process_touch()
{
    StickyTouchPress press = {};

    if (!sticky_touch_take_press(press)) {

        return false;
    }

    const MoodTrackerAction action =
        action_for_press(press);

    if (action == MoodTrackerAction::None) {

        return false;
    }

    const MoodTrackerPage previous_page =
        s_state.page;

    const bool redraw_needed =
        handle_action(action);

    // Clear queued presses if the layout changed.
    // Old touch coordinates must not trigger
    // controls on the new page.

    if (previous_page != s_state.page) {

        sticky_touch_clear_press();
    }

    return redraw_needed;
}

// ======================================================
// SCHEDULE NEXT RTC CHECK
// ======================================================

void schedule_date_check()
{
    s_next_date_check_us =
        esp_timer_get_time() +
        kDateCheckIntervalUs;
}

// ======================================================
// RETURN TO TODAY REQUEST
// ======================================================

bool process_navigation_request()
{
    if (!s_return_to_today_requested.exchange(
            false)) {

        return false;
    }

    return navigate_to(
        MoodTrackerPage::Today);
}

// ======================================================
// APPLICATION TASK
// ======================================================

void app_task(void *)
{
    sticky_touch_clear_press();

    // Load persistent records before enabling
    // any modification of the stored history.

    load_history();

    initialize_day(
        read_current_date());

    schedule_date_check();

    render_page(false);

    STICKY_LOGI(
        kTag,
        "mood_tracker=ready pages=5 result=ok");

    while (true) {

        // Cooperative application pause.
        //
        // While paused, the global launcher or another
        // app owns the shared display and touch input.

        if (sticky_app_lifecycle_checkpoint(
                s_lifecycle)) {

            sticky_touch_clear_press();

            // Apply pending home-navigation requests.

            process_navigation_request();

            // Refresh the date after the user
            // returns to Mood Tracker.

            synchronize_date();

            schedule_date_check();

            render_page(false);
        }

        bool redraw_needed = false;

        bool page_changed = false;

        // ==============================================
        // EXTERNAL NAVIGATION
        // ==============================================

        const MoodTrackerPage previous_page =
            s_state.page;

        if (process_navigation_request()) {

            redraw_needed = true;
        }

        // ==============================================
        // DATE CHECK
        // ==============================================

        if (esp_timer_get_time() >=
            s_next_date_check_us) {

            if (synchronize_date()) {

                redraw_needed = true;
            }

            schedule_date_check();
        }

        // ==============================================
        // USER INPUT
        // ==============================================

        if (process_touch()) {

            redraw_needed = true;
        }

        page_changed =
            previous_page != s_state.page;

        // ==============================================
        // DISPLAY UPDATE
        // ==============================================

        if (redraw_needed) {

            // Full refresh for page transitions.
            // Partial refresh for simple selections.

            render_page(!page_changed);
        }

        // No continuous animation.
        // No background network calls.
        // No continuous display refresh.

        vTaskDelay(kPollInterval);
    }
}

}  // namespace

// ======================================================
// PUBLIC APPLICATION LIFECYCLE
// ======================================================

// ======================================================
// START
// ======================================================

esp_err_t mood_tracker_app_start(
    Canvas &canvas)
{
    app_log_register_tag(kTag);

    if (s_app_task != nullptr) {

        return ESP_OK;
    }

    s_canvas = &canvas;

    if (xTaskCreate(
            app_task,
            "mood_tracker",
            kTaskStackSize,
            nullptr,
            kTaskPriority,
            &s_app_task) != pdPASS) {

        s_canvas = nullptr;

        return ESP_ERR_NO_MEM;
    }

    return ESP_OK;
}

// ======================================================
// PAUSE
// ======================================================

esp_err_t mood_tracker_app_pause()
{
    return sticky_app_lifecycle_pause(
        s_lifecycle,
        s_app_task);
}

// ======================================================
// RESUME
// ======================================================

esp_err_t mood_tracker_app_resume()
{
    if (s_app_task == nullptr) {

        return ESP_ERR_INVALID_STATE;
    }

    sticky_app_lifecycle_resume(
        s_lifecycle);

    return ESP_OK;
}

// ======================================================
// PREPARE FOR POWER SLEEP
// ======================================================

esp_err_t mood_tracker_app_prepare_power_sleep()
{
    const esp_err_t result =
        mood_tracker_app_pause();

    if (result != ESP_OK) {

        return result;
    }

    // Protect unfinished mood check-ins.
    // Only explicit user saves write to flash.

    if (s_has_unsaved_changes.load()) {

        sticky_app_lifecycle_resume(
            s_lifecycle);

        return ESP_ERR_INVALID_STATE;
    }

    // Saved records already reside in NVS.
    // No additional write is necessary.

    return ESP_OK;
}

// ======================================================
// AUTOMATIC SLEEP TIMEOUT
// ======================================================

uint32_t mood_tracker_app_power_sleep_timeout_ms()
{
    // Do not enter automatic deep sleep
    // with an unfinished check-in.

    if (s_has_unsaved_changes.load()) {

        return 0U;
    }

    return kSleepTimeoutMs;
}

// ======================================================
// EXTERNAL NAVIGATION
// ======================================================

esp_err_t mood_tracker_app_return_to_today()
{
    if (s_app_task == nullptr) {

        return ESP_ERR_INVALID_STATE;
    }

    // The application task handles the actual
    // page transition, avoiding concurrent drawing.

    s_return_to_today_requested.store(true);

    return ESP_OK;
}

bool mood_tracker_app_take_launcher_request()
{
    return s_launcher_requested.exchange(false);
}
