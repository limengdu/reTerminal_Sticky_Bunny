#pragma once

enum class StickyAppId {
    DesktopPet,
    Pomodoro,
    StatusBoard,
    BookOfAnswers,
    MoodTracker,
    HabitGarden,
};

// Returns the stable English identifier used by launcher logs.
const char *sticky_app_id_name(StickyAppId app);
