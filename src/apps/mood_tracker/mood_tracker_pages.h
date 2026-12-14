
#pragma once

#include <cstdint>

#include "canvas.h"
#include "mood_tracker_state.h"
#include "mood_tracker_storage.h"

// ======================================================
// FLORZINHA MOOD TRACKER
// User Interface V1.0
// ======================================================

enum class MoodTrackerAction : uint8_t {

    None,

    // Navigation
    Back,
    OpenToday,
    OpenHolistic,
    OpenActivities,
    OpenHistory,
    OpenInsights,

    // Mood
    MoodDifficult,
    MoodLow,
    MoodOkay,
    MoodGood,
    MoodAmazing,

    // Energy
    EnergyLow,
    EnergyBalanced,
    EnergyHigh,
    EnergyClear,

    // Mental clarity
    ClarityCloudy,
    ClarityNormal,
    ClarityClear,
    ClaritySkip,

    // Inner peace
    PeaceRestless,
    PeaceBalanced,
    PeaceCalm,
    PeaceSkip,

    // Sleep quality
    SleepPoor,
    SleepOkay,
    SleepRestful,
    SleepSkip,

    // Activity tags
    ActivityWork,
    ActivityExercise,
    ActivityNature,
    ActivityMeditation,
    ActivityFamily,
    ActivityFriends,
    ActivityCreativity,
    ActivityMusic,
    ActivityRelaxation,
    ActivityTravel,
    ActivitySelfCare,
    ActivitySpirituality,

    // Persistence
    Save,

    // History navigation
    PreviousMonth,
    NextMonth,

    // Statistics periods
    PeriodWeek,
    PeriodMonth,
    PeriodYear,
    PeriodAllTime
};

// ======================================================
// PAGE RENDERING
// ======================================================

void mood_tracker_page_render(
    Canvas &canvas,
    const MoodTrackerState &state,
    const MoodTrackerHistory &history);

void mood_tracker_page_render_today(
    Canvas &canvas,
    const MoodTrackerState &state);

void mood_tracker_page_render_holistic(
    Canvas &canvas,
    const MoodTrackerState &state);

void mood_tracker_page_render_activities(
    Canvas &canvas,
    const MoodTrackerState &state);

void mood_tracker_page_render_history(
    Canvas &canvas,
    const MoodTrackerState &state,
    const MoodTrackerHistory &history);

void mood_tracker_page_render_insights(
    Canvas &canvas,
    const MoodTrackerState &state,
    const MoodTrackerHistory &history);

// ======================================================
// TOUCH INPUT
// ======================================================

// Coordinates must be converted from physical
// touch coordinates into logical portrait coordinates.

MoodTrackerAction mood_tracker_page_action_at(
    MoodTrackerPage page,
    int x,
    int y);

// ======================================================
// ACTION MAPPING
// ======================================================

bool mood_tracker_action_mood(
    MoodTrackerAction action,
    MoodLevel &mood);

bool mood_tracker_action_energy(
    MoodTrackerAction action,
    EnergyLevel &energy);

bool mood_tracker_action_clarity(
    MoodTrackerAction action,
    MentalClarity &clarity);

bool mood_tracker_action_peace(
    MoodTrackerAction action,
    InnerPeace &peace);

bool mood_tracker_action_sleep(
    MoodTrackerAction action,
    SleepQuality &quality);

bool mood_tracker_action_activity(
    MoodTrackerAction action,
    MoodActivity &activity);

bool mood_tracker_action_period(
    MoodTrackerAction action,
    MoodTrackerPeriod &period);
