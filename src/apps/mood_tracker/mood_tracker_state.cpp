
#include "mood_tracker_state.h"

#include <algorithm>

namespace {

// ======================================================
// CALENDAR HELPERS
// ======================================================

constexpr uint16_t kMinimumYear = 1970U;
constexpr uint16_t kMaximumYear = 9999U;

constexpr uint16_t kActivityMask = 0x0FFFU;

bool is_leap_year(uint16_t year)
{
    return (year % 4U == 0U) &&
           ((year % 100U != 0U) ||
            (year % 400U == 0U));
}

uint16_t date_year(uint32_t date_key)
{
    return static_cast<uint16_t>(date_key / 10000U);
}

uint8_t date_month(uint32_t date_key)
{
    return static_cast<uint8_t>(
        (date_key / 100U) % 100U);
}

uint8_t date_day(uint32_t date_key)
{
    return static_cast<uint8_t>(date_key % 100U);
}

uint32_t make_date(
    uint16_t year,
    uint8_t month,
    uint8_t day)
{
    return static_cast<uint32_t>(year) * 10000U +
           static_cast<uint32_t>(month) * 100U +
           static_cast<uint32_t>(day);
}

// ======================================================
// ENUM VALIDATION
// ======================================================

template <typename Enum>
bool enum_value_valid(Enum value, uint8_t maximum)
{
    return static_cast<uint8_t>(value) <= maximum;
}

template <typename Enum>
bool update_field(
    MoodTrackerState &state,
    Enum &field,
    Enum value,
    uint8_t maximum)
{
    if (!enum_value_valid(value, maximum)) {
        return false;
    }

    if (field == value) {
        return false;
    }

    field = value;
    state.has_unsaved_changes = true;
    state.storage_error = false;

    return true;
}

bool valid_activity(MoodActivity activity)
{
    const uint16_t bit =
        static_cast<uint16_t>(activity);

    return bit != 0U &&
           (bit & kActivityMask) == bit &&
           (bit & (bit - 1U)) == 0U;
}

// ======================================================
// STATISTICS HELPERS
// ======================================================

float safe_average(
    uint32_t sum,
    uint32_t count)
{
    if (count == 0U) {
        return 0.0F;
    }

    return static_cast<float>(sum) /
           static_cast<float>(count);
}

void accumulate_optional(
    uint8_t value,
    uint32_t &sum,
    uint32_t &count)
{
    if (value != 0U) {
        sum += value;
        ++count;
    }
}

}  // namespace

// ======================================================
// CALENDAR DATE VALIDATION
// ======================================================

uint8_t mood_tracker_days_in_month(
    uint16_t year,
    uint8_t month)
{
    if (year < kMinimumYear ||
        year > kMaximumYear ||
        month < 1U ||
        month > 12U) {

        return 0U;
    }

    switch (month) {

    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:

        return 31U;

    case 4:
    case 6:
    case 9:
    case 11:

        return 30U;

    case 2:

        return is_leap_year(year) ? 29U : 28U;

    default:

        return 0U;
    }
}

bool mood_tracker_is_valid_date(uint32_t date_key)
{
    const uint16_t year = date_year(date_key);
    const uint8_t month = date_month(date_key);
    const uint8_t day = date_day(date_key);

    if (date_key < 19700101U ||
        date_key > 99991231U) {

        return false;
    }

    const uint8_t days =
        mood_tracker_days_in_month(year, month);

    return days != 0U &&
           day >= 1U &&
           day <= days;
}

// ======================================================
// PREVIOUS CALENDAR DAY
// ======================================================

uint32_t mood_tracker_previous_day(uint32_t date_key)
{
    if (!mood_tracker_is_valid_date(date_key)) {
        return 0U;
    }

    uint16_t year = date_year(date_key);
    uint8_t month = date_month(date_key);
    uint8_t day = date_day(date_key);

    if (day > 1U) {

        --day;

    } else {

        if (month > 1U) {

            --month;

        } else {

            if (year <= kMinimumYear) {
                return 0U;
            }

            --year;
            month = 12U;
        }

        day = mood_tracker_days_in_month(year, month);
    }

    return make_date(year, month, day);
}

// ======================================================
// NEXT CALENDAR DAY
// ======================================================

uint32_t mood_tracker_next_day(uint32_t date_key)
{
    if (!mood_tracker_is_valid_date(date_key)) {
        return 0U;
    }

    uint16_t year = date_year(date_key);
    uint8_t month = date_month(date_key);
    uint8_t day = date_day(date_key);

    const uint8_t days =
        mood_tracker_days_in_month(year, month);

    if (day < days) {

        ++day;

    } else {

        day = 1U;

        if (month < 12U) {

            ++month;

        } else {

            if (year >= kMaximumYear) {
                return 0U;
            }

            ++year;
            month = 1U;
        }
    }

    return make_date(year, month, day);
}

// ======================================================
// INITIALIZE DAILY CHECK-IN
// ======================================================

void mood_tracker_state_initialize(
    MoodTrackerState &state,
    uint32_t date_key,
    const MoodEntry *existing_entry)
{
    state = {};

    state.page = MoodTrackerPage::Today;
    state.period = MoodTrackerPeriod::Week;

    if (!mood_tracker_is_valid_date(date_key)) {
        return;
    }

    state.today.date_key = date_key;

    state.selected_year = date_year(date_key);
    state.selected_month = date_month(date_key);

    if (existing_entry != nullptr &&
        existing_entry->date_key == date_key &&
        mood_tracker_entry_is_valid(*existing_entry)) {

        state.today = *existing_entry;
        state.saved_today = true;
    }

    state.has_unsaved_changes = false;
    state.storage_error = false;
}

// ======================================================
// PAGE NAVIGATION
// ======================================================

void mood_tracker_state_set_page(
    MoodTrackerState &state,
    MoodTrackerPage page)
{
    state.page = page;
}

void mood_tracker_state_set_period(
    MoodTrackerState &state,
    MoodTrackerPeriod period)
{
    state.period = period;
}

// ======================================================
// DAILY MOOD
// ======================================================

bool mood_tracker_state_set_mood(
    MoodTrackerState &state,
    MoodLevel mood)
{
    return update_field(
        state,
        state.today.mood,
        mood,
        5U);
}

// ======================================================
// PHYSICAL ENERGY
// ======================================================

bool mood_tracker_state_set_energy(
    MoodTrackerState &state,
    EnergyLevel energy)
{
    return update_field(
        state,
        state.today.energy,
        energy,
        3U);
}

// ======================================================
// MENTAL CLARITY
// ======================================================

bool mood_tracker_state_set_mental_clarity(
    MoodTrackerState &state,
    MentalClarity clarity)
{
    return update_field(
        state,
        state.today.mental_clarity,
        clarity,
        3U);
}

// ======================================================
// INNER PEACE
// ======================================================

bool mood_tracker_state_set_inner_peace(
    MoodTrackerState &state,
    InnerPeace peace)
{
    return update_field(
        state,
        state.today.inner_peace,
        peace,
        3U);
}

// ======================================================
// SLEEP QUALITY
// ======================================================

bool mood_tracker_state_set_sleep_quality(
    MoodTrackerState &state,
    SleepQuality quality)
{
    return update_field(
        state,
        state.today.sleep_quality,
        quality,
        3U);
}

// ======================================================
// DAILY ACTIVITY TAGS
// ======================================================

bool mood_tracker_state_toggle_activity(
    MoodTrackerState &state,
    MoodActivity activity)
{
    if (!valid_activity(activity)) {
        return false;
    }

    const uint16_t bit =
        static_cast<uint16_t>(activity);

    state.today.activity_tags ^= bit;

    state.has_unsaved_changes = true;
    state.storage_error = false;

    return true;
}

bool mood_tracker_state_has_activity(
    const MoodTrackerState &state,
    MoodActivity activity)
{
    if (!valid_activity(activity)) {
        return false;
    }

    const uint16_t bit =
        static_cast<uint16_t>(activity);

    return (state.today.activity_tags & bit) != 0U;
}

// ======================================================
// ENTRY VALIDATION
// ======================================================

bool mood_tracker_entry_is_valid(
    const MoodEntry &entry)
{
    if (!mood_tracker_is_valid_date(entry.date_key)) {
        return false;
    }

    if (entry.mood == MoodLevel::NotRecorded) {
        return false;
    }

    if (!enum_value_valid(entry.mood, 5U) ||
        !enum_value_valid(entry.energy, 3U) ||
        !enum_value_valid(entry.mental_clarity, 3U) ||
        !enum_value_valid(entry.inner_peace, 3U) ||
        !enum_value_valid(entry.sleep_quality, 3U)) {

        return false;
    }

    if ((entry.activity_tags & kActivityMask) !=
        entry.activity_tags) {

        return false;
    }

    return true;
}

bool mood_tracker_state_can_save(
    const MoodTrackerState &state)
{
    return mood_tracker_entry_is_valid(state.today) &&
           (state.has_unsaved_changes ||
            !state.saved_today);
}

// ======================================================
// STORAGE RESULT HANDLING
// ======================================================

void mood_tracker_state_mark_saved(
    MoodTrackerState &state)
{
    state.saved_today = true;
    state.has_unsaved_changes = false;
    state.storage_error = false;
}

void mood_tracker_state_mark_storage_error(
    MoodTrackerState &state)
{
    state.storage_error = true;
}

// ======================================================
// MONTHLY HISTORY NAVIGATION
// ======================================================

bool mood_tracker_state_previous_month(
    MoodTrackerState &state)
{
    if (state.selected_year < kMinimumYear ||
        state.selected_year > kMaximumYear ||
        state.selected_month < 1U ||
        state.selected_month > 12U) {

        return false;
    }

    if (state.selected_month > 1U) {

        --state.selected_month;

    } else {

        if (state.selected_year <= kMinimumYear) {
            return false;
        }

        --state.selected_year;
        state.selected_month = 12U;
    }

    return true;
}

bool mood_tracker_state_next_month(
    MoodTrackerState &state)
{
    if (state.selected_year < kMinimumYear ||
        state.selected_year > kMaximumYear ||
        state.selected_month < 1U ||
        state.selected_month > 12U) {

        return false;
    }

    if (state.selected_month < 12U) {

        ++state.selected_month;

    } else {

        if (state.selected_year >= kMaximumYear) {
            return false;
        }

        ++state.selected_year;
        state.selected_month = 1U;
    }

    return true;
}

// ======================================================
// MOOD LABELS
// ======================================================

const char *mood_tracker_mood_label(MoodLevel mood)
{
    switch (mood) {

    case MoodLevel::Amazing:
        return "AMAZING";

    case MoodLevel::Good:
        return "GOOD";

    case MoodLevel::Okay:
        return "OKAY";

    case MoodLevel::Low:
        return "LOW";

    case MoodLevel::Difficult:
        return "DIFFICULT";

    case MoodLevel::NotRecorded:
    default:
        return "NOT RECORDED";
    }
}

// ======================================================
// ENERGY LABELS
// ======================================================

const char *mood_tracker_energy_label(
    EnergyLevel energy)
{
    switch (energy) {

    case EnergyLevel::Low:
        return "LOW";

    case EnergyLevel::Balanced:
        return "BALANCED";

    case EnergyLevel::High:
        return "HIGH";

    case EnergyLevel::NotRecorded:
    default:
        return "NOT RECORDED";
    }
}

// ======================================================
// MENTAL CLARITY LABELS
// ======================================================

const char *mood_tracker_clarity_label(
    MentalClarity clarity)
{
    switch (clarity) {

    case MentalClarity::Cloudy:
        return "CLOUDY";

    case MentalClarity::Normal:
        return "NORMAL";

    case MentalClarity::Clear:
        return "CLEAR";

    case MentalClarity::NotRecorded:
    default:
        return "NOT RECORDED";
    }
}

// ======================================================
// INNER PEACE LABELS
// ======================================================

const char *mood_tracker_peace_label(InnerPeace peace)
{
    switch (peace) {

    case InnerPeace::Restless:
        return "RESTLESS";

    case InnerPeace::Balanced:
        return "BALANCED";

    case InnerPeace::Calm:
        return "CALM";

    case InnerPeace::NotRecorded:
    default:
        return "NOT RECORDED";
    }
}

// ======================================================
// SLEEP QUALITY LABELS
// ======================================================

const char *mood_tracker_sleep_label(
    SleepQuality quality)
{
    switch (quality) {

    case SleepQuality::Poor:
        return "POOR";

    case SleepQuality::Okay:
        return "OKAY";

    case SleepQuality::Restful:
        return "RESTFUL";

    case SleepQuality::NotRecorded:
    default:
        return "NOT RECORDED";
    }
}

// ======================================================
// ACTIVITY LABELS
// ======================================================

const char *mood_tracker_activity_label(
    MoodActivity activity)
{
    switch (activity) {

    case MoodActivity::Work:
        return "WORK";

    case MoodActivity::Exercise:
        return "EXERCISE";

    case MoodActivity::Nature:
        return "NATURE";

    case MoodActivity::Meditation:
        return "MEDITATION";

    case MoodActivity::Family:
        return "FAMILY";

    case MoodActivity::Friends:
        return "FRIENDS";

    case MoodActivity::Creativity:
        return "CREATIVITY";

    case MoodActivity::Music:
        return "MUSIC";

    case MoodActivity::Relaxation:
        return "RELAXATION";

    case MoodActivity::Travel:
        return "TRAVEL";

    case MoodActivity::SelfCare:
        return "SELF CARE";

    case MoodActivity::Spirituality:
        return "SPIRITUALITY";

    case MoodActivity::None:
    default:
        return "NONE";
    }
}

// ======================================================
// FLORZINHA - PERSONALIZED WELLBEING RESPONSES
// ======================================================

const char *mood_tracker_response(
    MoodLevel mood,
    uint32_t variant)
{
    static constexpr const char *kAmazing[] = {

        "UAGU! WHAT A BEAUTIFUL DAY!",
        "OH BUDUUU! YOU ARE SO BULU!",
        "LET YOUR LITTLE LIGHT SHINE.",
        "CELEBRATE THIS BEAUTIFUL MOMENT.",
        "THE UNIVERSE IS FULL OF WONDER.",
        "MELEM BULU MELEM!",
        "ENJOY THIS MOMENT, LITTLE BUFU.",
        "LET'S MAKE A BEAUTIFUL MEMORY."
    };

    static constexpr const char *kGood[] = {

        "TODAY FEELS VERY BULU!",
        "ENJOY THE LITTLE THINGS.",
        "HI XUBULU! KEEP THAT LITTLE SMILE.",
        "GOOD ENERGY, LITTLE PAWS.",
        "LET GRATITUDE FILL YOUR HEART.",
        "A LITTLE JOY GOES A LONG WAY.",
        "UAGU! WHAT A LOVELY DAY.",
        "MAY YOUR DAY STAY MELEM."
    };

    static constexpr const char *kOkay[] = {

        "ONE LITTLE STEP AT A TIME.",
        "NOT EVERY DAY HAS TO BE AMAZING.",
        "LET'S HAVE A MELEM MOMENT.",
        "TAKE YOUR TIME, BUFU.",
        "THERE IS BEAUTY IN ORDINARY DAYS.",
        "FIND YOUR OWN LITTLE RHYTHM.",
        "YOU CAN TAKE TODAY AS IT COMES.",
        "EVEN THE MOON HAS DIFFERENT PHASES."
    };

    static constexpr const char *kLow[] = {

        "BE GENTLE WITH YOURSELF, BUFU.",
        "IT IS OKAY TO REST TODAY.",
        "SOME DAYS ARE A LITTLE CLOUDY.",
        "LET'S TAKE TODAY GENTLY.",
        "YOUR FEELINGS DESERVE KINDNESS.",
        "ONE LITTLE BULU AT A TIME.",
        "EVEN FLOWERS NEED A LITTLE RAIN.",
        "MAKE SPACE FOR YOURSELF TODAY."
    };

    static constexpr const char *kDifficult[] = {

        "BE KIND TO YOURSELF, XUBULU.",
        "YOU DO NOT HAVE TO RUSH.",
        "TODAY CAN BE A DAY FOR REST.",
        "YOUR FEELINGS MATTER.",
        "TAKE ONE SMALL STEP AT A TIME.",
        "IT IS OKAY TO ASK SOMEONE FOR HELP.",
        "YOU DESERVE CARE AND KINDNESS.",
        "GIVE YOURSELF A LITTLE MELEM MOMENT."
    };

    switch (mood) {

    case MoodLevel::Amazing:
        return kAmazing[
            variant %
            (sizeof(kAmazing) / sizeof(kAmazing[0]))];

    case MoodLevel::Good:
        return kGood[
            variant %
            (sizeof(kGood) / sizeof(kGood[0]))];

    case MoodLevel::Okay:
        return kOkay[
            variant %
            (sizeof(kOkay) / sizeof(kOkay[0]))];

    case MoodLevel::Low:
        return kLow[
            variant %
            (sizeof(kLow) / sizeof(kLow[0]))];

    case MoodLevel::Difficult:
        return kDifficult[
            variant %
            (sizeof(kDifficult) / sizeof(kDifficult[0]))];

    case MoodLevel::NotRecorded:
    default:
        return "HOW ARE YOU FEELING TODAY, BUFU?";
    }
}

// ======================================================
// FIND A DAILY MOOD RECORD
// ======================================================

const MoodEntry *mood_tracker_find_entry(
    const MoodEntry *entries,
    size_t count,
    uint32_t date_key)
{
    if (entries == nullptr ||
        !mood_tracker_is_valid_date(date_key)) {

        return nullptr;
    }

    // Storage will maintain unique daily records.
    // Searching backwards also prefers the latest
    // valid record if duplicates are encountered.

    for (size_t index = count; index > 0U; --index) {

        const MoodEntry &entry = entries[index - 1U];

        if (entry.date_key == date_key &&
            mood_tracker_entry_is_valid(entry)) {

            return &entry;
        }
    }

    return nullptr;
}

// ======================================================
// STATISTICS PERIOD START
//
// Week: last 7 calendar days
// Month: last 30 calendar days
// Year: last 365 calendar days
// AllTime: all available valid records
// ======================================================

uint32_t mood_tracker_period_start(
    uint32_t today,
    MoodTrackerPeriod period)
{
    if (!mood_tracker_is_valid_date(today)) {
        return 0U;
    }

    uint16_t days = 0U;

    switch (period) {

    case MoodTrackerPeriod::Week:
        days = 7U;
        break;

    case MoodTrackerPeriod::Month:
        days = 30U;
        break;

    case MoodTrackerPeriod::Year:
        days = 365U;
        break;

    case MoodTrackerPeriod::AllTime:
    default:
        return 19700101U;
    }

    uint32_t start = today;

    for (uint16_t index = 1U; index < days; ++index) {

        const uint32_t previous =
            mood_tracker_previous_day(start);

        if (previous == 0U) {
            break;
        }

        start = previous;
    }

    return start;
}

// ======================================================
// CALCULATE WELLBEING STATISTICS
//
// Input contract:
// Storage supplies records in ascending date order,
// with no more than one valid record per day.
// ======================================================

MoodStatistics mood_tracker_calculate_statistics(
    const MoodEntry *entries,
    size_t count,
    uint32_t today,
    MoodTrackerPeriod period)
{
    MoodStatistics statistics = {};

    if (entries == nullptr ||
        count == 0U ||
        !mood_tracker_is_valid_date(today)) {

        return statistics;
    }

    const uint32_t start_date =
        mood_tracker_period_start(today, period);

    uint32_t mood_sum = 0U;

    uint32_t energy_sum = 0U;
    uint32_t energy_count = 0U;

    uint32_t clarity_sum = 0U;
    uint32_t clarity_count = 0U;

    uint32_t peace_sum = 0U;
    uint32_t peace_count = 0U;

    uint32_t sleep_sum = 0U;
    uint32_t sleep_count = 0U;

    uint32_t previous_date = 0U;
    uint32_t running_streak = 0U;

    // Calculate lifetime tracking streaks and
    // period-specific wellbeing statistics.

    for (size_t index = 0U; index < count; ++index) {

        const MoodEntry &entry = entries[index];

        if (!mood_tracker_entry_is_valid(entry) ||
            entry.date_key > today) {

            continue;
        }

        // Ignore duplicate or out-of-order records.
        if (previous_date != 0U &&
            entry.date_key <= previous_date) {

            continue;
        }

        // ----------------------------------------------
        // Lifetime streak calculation
        // ----------------------------------------------

        if (previous_date != 0U &&
            mood_tracker_next_day(previous_date) ==
                entry.date_key) {

            ++running_streak;

        } else {

            running_streak = 1U;
        }

        statistics.longest_streak =
            std::max(
                statistics.longest_streak,
                running_streak);

        previous_date = entry.date_key;

        // ----------------------------------------------
        // Period-specific statistics
        // ----------------------------------------------

        if (entry.date_key < start_date) {
            continue;
        }

        const uint8_t mood =
            static_cast<uint8_t>(entry.mood);

        ++statistics.recorded_days;

        mood_sum += mood;

        ++statistics.mood_distribution[mood];

        accumulate_optional(
            static_cast<uint8_t>(entry.energy),
            energy_sum,
            energy_count);

        accumulate_optional(
            static_cast<uint8_t>(entry.mental_clarity),
            clarity_sum,
            clarity_count);

        accumulate_optional(
            static_cast<uint8_t>(entry.inner_peace),
            peace_sum,
            peace_count);

        accumulate_optional(
            static_cast<uint8_t>(entry.sleep_quality),
            sleep_sum,
            sleep_count);
    }

    // A streak remains active if the latest record
    // is today or yesterday.
    // Not having checked in yet today does not
    // immediately break yesterday's streak.

    const uint32_t yesterday =
        mood_tracker_previous_day(today);

    if (previous_date != 0U &&
        (previous_date == today ||
         previous_date == yesterday)) {

        statistics.current_streak = running_streak;
    }

    // ----------------------------------------------
    // Final averages
    // ----------------------------------------------

    statistics.average_mood =
        safe_average(
            mood_sum,
            statistics.recorded_days);

    statistics.average_energy =
        safe_average(
            energy_sum,
            energy_count);

    statistics.average_mental_clarity =
        safe_average(
            clarity_sum,
            clarity_count);

    statistics.average_inner_peace =
        safe_average(
            peace_sum,
            peace_count);

    statistics.average_sleep_quality =
        safe_average(
            sleep_sum,
            sleep_count);

    return statistics;
}
