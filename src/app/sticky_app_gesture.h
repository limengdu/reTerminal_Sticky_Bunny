
#pragma once

#include <cstdint>

enum class StickyAppGestureAction : uint8_t {

    None,

    OpenLauncher,

    CloseLauncher,

    // New launcher pagination gestures.

    NextLauncherPage,

    PreviousLauncherPage
};

struct StickyAppGestureSample {

    int width = 0;
    int height = 0;

    int start_x = 0;
    int start_y = 0;

    int end_x = 0;
    int end_y = 0;

    uint32_t duration_ms = 0U;

    bool launcher_open = false;
};

// Classifies launcher gestures using the
// current logical display orientation.

StickyAppGestureAction sticky_app_gesture_classify(
    const StickyAppGestureSample &sample);
