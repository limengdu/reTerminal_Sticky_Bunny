
#pragma once

#include <cstdint>

#include "sticky_app_id.h"

class Canvas;

// ======================================================
// LAUNCHER PAGINATION
// ======================================================

constexpr uint8_t kLauncherPageCount = 2U;

enum class LauncherPageAction : uint8_t {

    None,

    PreviousPage,

    NextPage
};

// ======================================================
// LAUNCHER RENDERING
// ======================================================

void app_page_render_launcher(
    Canvas &canvas,
    StickyAppId current_app,
    uint8_t page = 0U);

// ======================================================
// APPLICATION TOUCH SELECTION
// ======================================================

bool app_page_launcher_app_at(
    int width,
    int height,
    int x,
    int y,
    StickyAppId &selected_app,
    uint8_t page = 0U);

// ======================================================
// PAGE NAVIGATION
// ======================================================

LauncherPageAction app_page_launcher_navigation_at(
    int width,
    int height,
    int x,
    int y,
    uint8_t current_page);

// ======================================================
// ORIGINAL DEBUG TUTORIAL
// ======================================================

bool app_page_launcher_tutorial_at(
    int width,
    int height,
    int x,
    int y);
