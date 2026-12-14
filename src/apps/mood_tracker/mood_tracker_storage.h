
#pragma once

#include <cstddef>
#include <cstdint>

#include "esp_err.h"
#include "mood_tracker_state.h"

// ======================================================
// FLORZINHA MOOD TRACKER
// Persistent Storage V1.0
// ======================================================

// Maximum number of daily records for the MVP.
constexpr size_t kMoodTrackerMaximumEntries = 365U;

// Persistent storage format version.
constexpr uint32_t kMoodTrackerStorageVersion = 1U;

// ======================================================
// MOOD HISTORY
// ======================================================

struct MoodTrackerHistory {

    MoodEntry entries[kMoodTrackerMaximumEntries] = {};

    size_t count = 0U;
};

// ======================================================
// STORAGE API
// ======================================================

// Load complete mood history from persistent storage.
esp_err_t mood_tracker_storage_load(
    MoodTrackerHistory &history);

// Save complete validated mood history.
esp_err_t mood_tracker_storage_save(
    const MoodTrackerHistory &history);

// Insert or update a daily mood entry.
// Entries remain sorted by date.
esp_err_t mood_tracker_storage_upsert(
    MoodTrackerHistory &history,
    const MoodEntry &entry);

// Find an entry for a specific calendar day.
const MoodEntry *mood_tracker_storage_find(
    const MoodTrackerHistory &history,
    uint32_t date_key);

// Delete one daily mood entry.
esp_err_t mood_tracker_storage_delete(
    MoodTrackerHistory &history,
    uint32_t date_key);

// Delete all Mood Tracker records.
// Does not erase Florzinha's pet progress.
esp_err_t mood_tracker_storage_clear(
    MoodTrackerHistory &history);

// Return the number of stored daily records.
size_t mood_tracker_storage_count(
    const MoodTrackerHistory &history);

// Check whether the history has reached its limit.
bool mood_tracker_storage_is_full(
    const MoodTrackerHistory &history);

// Calculate statistics from persistent history.
MoodStatistics mood_tracker_storage_statistics(
    const MoodTrackerHistory &history,
    uint32_t today,
    MoodTrackerPeriod period);
