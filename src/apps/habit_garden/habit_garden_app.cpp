#include "habit_garden_app.h"

#include "app_log.h"
#include "canvas.h"
#include "esp_timer.h"
#include "habit_garden_pages.h"
#include "mood_tracker_state.h"
#include "nvs.h"
#include "sticky_app_lifecycle.h"
#include "sticky_display.h"
#include "sticky_rtc.h"
#include "sticky_touch.h"

namespace {
constexpr char kTag[] = "sticky_garden";
constexpr char kNamespace[] = "sticky_garden";
constexpr char kRecord[] = "garden";
constexpr uint32_t kVersion = 1;
constexpr int64_t kClockIntervalUs = 60LL * 1000 * 1000;

struct GardenRecord {
    uint32_t version = kVersion;
    HabitGardenState garden{};
};

TaskHandle_t s_task = nullptr;
Canvas *s_canvas = nullptr;
StickyAppLifecycle s_lifecycle;
HabitGardenState s_garden;
HabitGardenUi s_ui;
uint32_t s_today = 0;
const char *s_notice = nullptr;
bool s_storage_usable = false;

esp_err_t load()
{
    nvs_handle_t handle;
    esp_err_t result = nvs_open(kNamespace, NVS_READONLY, &handle);
    if (result == ESP_ERR_NVS_NOT_FOUND) {
        return ESP_OK;
    }
    if (result != ESP_OK) {
        return result;
    }

    GardenRecord record;
    size_t bytes = sizeof(record);
    result = nvs_get_blob(handle, kRecord, &record, &bytes);
    nvs_close(handle);
    if (result == ESP_ERR_NVS_NOT_FOUND) {
        return ESP_OK;
    }
    if (result != ESP_OK) {
        return result;
    }
    if (bytes != sizeof(record) || record.version != kVersion || !habit_garden_valid(record.garden)) {
        return ESP_ERR_INVALID_STATE;
    }
    s_garden = record.garden;
    return ESP_OK;
}

bool save(const HabitGardenState &garden)
{
    if (!s_storage_usable) {
        s_notice = "Saved garden unavailable.";
        return false;
    }

    nvs_handle_t handle;
    esp_err_t result = nvs_open(kNamespace, NVS_READWRITE, &handle);
    if (result == ESP_OK) {
        const GardenRecord record{kVersion, garden};
        result = nvs_set_blob(handle, kRecord, &record, sizeof(record));
        if (result == ESP_OK) {
            result = nvs_commit(handle);
        }
        nvs_close(handle);
    }
    if (result != ESP_OK) {
        STICKY_LOGE(kTag, "save=%s", esp_err_to_name(result));
        s_notice = "Could not save. Try again.";
        return false;
    }

    s_garden = garden;
    return true;
}

uint32_t read_today()
{
    StickyRtcDateTime date{};
    if (sticky_rtc_read(date) != ESP_OK) {
        return 0;
    }
    const uint32_t day = date.year * 10000U + date.month * 100U + date.day;
    return mood_tracker_is_valid_date(day) ? day : 0U;
}

bool synchronize_date()
{
    const uint32_t previous = s_today;
    s_today = read_today();
    if (s_today / 100U > s_garden.current.month && s_garden.current.total() != 0 && s_storage_usable) {
        HabitGardenState candidate = s_garden;
        habit_garden_advance_month(candidate, s_today);
        if (save(candidate)) {
            s_ui.bouquet = 0;
            s_notice = "New bouquet harvested!";
            return true;
        }
        return true;
    }
    return previous != s_today;
}

void render()
{
    const char *notice = s_notice;
    if (!s_storage_usable) {
        notice = "Saved garden unavailable.";
    } else if (!notice && !s_today && s_ui.page == HabitGardenPage::Today) {
        notice = "Device date unavailable.";
    }
    habit_garden_render(*s_canvas, s_garden, s_ui, s_today, notice);
    if (s_ui.page == HabitGardenPage::Bouquets && s_garden.bouquet_count > 0) {
        sticky_display_refresh();
    } else {
        sticky_display_refresh_monochrome();
    }
    sticky_touch_clear_press();
}

bool process_touch(const StickyTouchPress &press)
{
    int x = 0;
    int y = 0;
    s_canvas->physical_to_logical(press.x, press.y, x, y);
    const auto action = habit_garden_press(s_ui, s_garden, s_canvas->width(), s_canvas->height(), x, y);
    if (action == HabitGardenAction::None) {
        return false;
    }
    s_notice = nullptr;

    if (action == HabitGardenAction::Save) {
        HabitGardenState candidate = s_garden;
        if (!habit_garden_plant(candidate, s_ui.name.data(), s_ui.bloom_days, s_ui.plant)) {
            s_notice = "Enter a unique habit name.";
        } else if (save(candidate)) {
            s_ui.page = HabitGardenPage::Today;
        }
    } else if (action == HabitGardenAction::CheckIn) {
        s_today = read_today();
        HabitGardenState candidate = s_garden;
        switch (habit_garden_check_in(candidate, s_ui.habit, s_today)) {
        case HabitGardenCheckIn::Recorded: {
            const bool harvested = candidate.current.month != s_garden.current.month &&
                                   s_garden.current.total() != 0;
            if (save(candidate) && harvested) {
                s_ui.bouquet = 0;
                s_notice = "New bouquet harvested!";
            }
            break;
        }
        case HabitGardenCheckIn::AlreadyRecorded:
            return true;
        case HabitGardenCheckIn::InvalidDate:
            s_notice = "Device date unavailable.";
            break;
        case HabitGardenCheckIn::DateBeforeLastCheckIn:
            s_notice = "Device date is behind your garden.";
            break;
        case HabitGardenCheckIn::InvalidHabit:
            return false;
        }
    }
    return true;
}

void garden_task(void *)
{
    const auto loaded = load();
    s_storage_usable = loaded == ESP_OK;
    if (!s_storage_usable) {
        STICKY_LOGE(kTag, "load=%s", esp_err_to_name(loaded));
    }
    synchronize_date();
    render();
    int64_t next_clock = esp_timer_get_time() + kClockIntervalUs;

    while (true) {
        bool redraw = false;
        if (sticky_app_lifecycle_checkpoint(s_lifecycle)) {
            sticky_touch_clear_press();
            s_notice = nullptr;
            synchronize_date();
            redraw = true;
        }
        const int64_t now = esp_timer_get_time();
        if (now >= next_clock) {
            redraw = synchronize_date() || redraw;
            next_clock = now + kClockIntervalUs;
        }
        StickyTouchPress press{};
        if (sticky_touch_take_press(press)) {
            redraw = process_touch(press) || redraw;
        }
        if (redraw) {
            render();
        }
        vTaskDelay(pdMS_TO_TICKS(40));
    }
}
}

esp_err_t habit_garden_app_start(Canvas &canvas)
{
    app_log_register_tag(kTag);
    s_canvas = &canvas;
    return xTaskCreate(garden_task, "habit_garden", 7168, nullptr, 3, &s_task) == pdPASS
               ? ESP_OK : ESP_ERR_NO_MEM;
}

esp_err_t habit_garden_app_pause()
{
    return sticky_app_lifecycle_pause(s_lifecycle, s_task);
}

esp_err_t habit_garden_app_resume()
{
    sticky_app_lifecycle_resume(s_lifecycle);
    return ESP_OK;
}
