
#pragma once

#include <cstdint>
#include <cstddef>

// ======================================================
// FLORZINHA MOOD TRACKER
// Data Model V1.0
// ======================================================

// Daily emotional wellbeing

enum class MoodLevel : uint8_t {
    NotRecorded = 0,
    Difficult = 1,
    Low = 2,
    Okay = 3,
    Good = 4,
    Amazing = 5
};

// Physical energy

enum class EnergyLevel : uint8_t {
    NotRecorded = 0,
    Low = 1,
    Balanced = 2,
    High = 3
};

// Mental clarity

enum class MentalClarity : uint8_t {
    NotRecorded = 0,
    Cloudy = 1,
    Normal = 2,
    Clear = 3
};

// Inner peace

enum class InnerPeace : uint8_t {
    NotRecorded = 0,
    Restless = 1,
    Balanced = 2,
    Calm = 3
};

// Sleep quality

enum class SleepQuality : uint8_t {
    NotRecorded = 0,
    Poor = 1,
    Okay = 2,
    Restful = 3
};

// Optional daily activity tags
// Multiple tags can be selected simultaneously.

enum class MoodActivity : uint16_t {
    None          = 0,
    Work          = 1U << 0,
    Exercise      = 1U << 1,
    Nature        = 1U << 2,
    Meditation    = 1U << 3,
    Family        = 1U << 4,
    Friends       = 1U << 5,
    Creativity    = 1U << 6,
    Music         = 1U << 7,
    Relaxation    = 1U << 8,
    Travel        = 1U << 9,
    SelfCare      = 1U << 10,
    Spirituality  = 1U << 11
};

// ======================================================
// DAILY MOOD RECORD
// One editable record per calendar day.
// ======================================================

struct MoodEntry {

    // Calendar date in YYYYMMDD format.
    // Example: 20261211
    uint32_t date_key = 0U;

    MoodLevel mood = MoodLevel::NotRecorded;

    EnergyLevel energy = EnergyLevel::NotRecorded;

    MentalClarity mental_clarity =
        MentalClarity::NotRecorded;

    InnerPeace inner_peace =
        InnerPeace::NotRecorded;

    SleepQuality sleep_quality =
        SleepQuality::NotRecorded;

    uint8_t flags = 0U;

    uint16_t activity_tags = 0U;
};

// ======================================================
// APPLICATION PAGES
// ======================================================

enum class MoodTrackerPage : uint8_t {
    Today,
    HolisticCheckIn,
    Activities,
    History,
    Insights
};

// ======================================================
// STATISTICS PERIOD
// ======================================================

enum class MoodTrackerPeriod : uint8_t {
    Week,
    Month,
    Year,
    AllTime
};

// ======================================================
// APPLICATION STATE
// ======================================================

struct MoodTrackerState {

    MoodTrackerPage page =
        MoodTrackerPage::Today;

    MoodTrackerPeriod period =
        MoodTrackerPeriod::Week;

    MoodEntry today = {};

    uint16_t selected_year = 0U;

    uint8_t selected_month = 0U;

    bool saved_today = false;

    bool has_unsaved_changes = false;

    bool storage_error = false;
};

// ======================================================
// CALCULATED MOOD STATISTICS
// ======================================================

struct MoodStatistics {

    uint32_t recorded_days = 0U;

    uint32_t current_streak = 0U;

    uint32_t longest_streak = 0U;

    float average_mood = 0.0F;

    float average_energy = 0.0F;

    float average_mental_clarity = 0.0F;

    float average_inner_peace = 0.0F;

    float average_sleep_quality = 0.0F;

    // Index 0 is unused.
    // Indexes 1-5 represent the five mood levels.
    uint32_t mood_distribution[6] = {};
};

// ======================================================
// MOOD TRACKER STATE MANAGEMENT API
// ======================================================

bool mood_tracker_is_valid_date(uint32_t date_key);

uint32_t mood_tracker_previous_day(uint32_t date_key);

uint32_t mood_tracker_next_day(uint32_t date_key);

uint8_t mood_tracker_days_in_month(
    uint16_t year,
    uint8_t month);

void mood_tracker_state_initialize(
    MoodTrackerState &state,
    uint32_t date_key,
    const MoodEntry *existing_entry = nullptr);

void mood_tracker_state_set_page(
    MoodTrackerState &state,
    MoodTrackerPage page);

void mood_tracker_state_set_period(
    MoodTrackerState &state,
    MoodTrackerPeriod period);

bool mood_tracker_state_set_mood(
    MoodTrackerState &state,
    MoodLevel mood);

bool mood_tracker_state_set_energy(
    MoodTrackerState &state,
    EnergyLevel energy);

bool mood_tracker_state_set_mental_clarity(
    MoodTrackerState &state,
    MentalClarity clarity);

bool mood_tracker_state_set_inner_peace(
    MoodTrackerState &state,
    InnerPeace peace);

bool mood_tracker_state_set_sleep_quality(
    MoodTrackerState &state,
    SleepQuality quality);

bool mood_tracker_state_toggle_activity(
    MoodTrackerState &state,
    MoodActivity activity);

bool mood_tracker_state_has_activity(
    const MoodTrackerState &state,
    MoodActivity activity);

bool mood_tracker_entry_is_valid(
    const MoodEntry &entry);

bool mood_tracker_state_can_save(
    const MoodTrackerState &state);

void mood_tracker_state_mark_saved(
    MoodTrackerState &state);

void mood_tracker_state_mark_storage_error(
    MoodTrackerState &state);

bool mood_tracker_state_previous_month(
    MoodTrackerState &state);

bool mood_tracker_state_next_month(
    MoodTrackerState &state);

const char *mood_tracker_mood_label(
    MoodLevel mood);

const char *mood_tracker_energy_label(
    EnergyLevel energy);

const char *mood_tracker_clarity_label(
    MentalClarity clarity);

const char *mood_tracker_peace_label(
    InnerPeace peace);

const char *mood_tracker_sleep_label(
    SleepQuality quality);

const char *mood_tracker_activity_label(
    MoodActivity activity);

const char *mood_tracker_response(
    MoodLevel mood,
    uint32_t variant = 0U);

const MoodEntry *mood_tracker_find_entry(
    const MoodEntry *entries,
    size_t count,
    uint32_t date_key);

uint32_t mood_tracker_period_start(
    uint32_t today,
    MoodTrackerPeriod period);

MoodStatistics mood_tracker_calculate_statistics(
    const MoodEntry *entries,
    size_t count,
    uint32_t today,
    MoodTrackerPeriod period);
