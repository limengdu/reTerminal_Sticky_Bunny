
#pragma once

#include <cstdint>

#include "canvas.h"
#include "esp_err.h"

// ======================================================
// FLORZINHA MOOD TRACKER
// Application Controller V1.0
// ======================================================

// Starts the standalone Mood Tracker application.
esp_err_t mood_tracker_app_start(Canvas &canvas);

// Pauses the application while another app
// or the launcher owns the display.
esp_err_t mood_tracker_app_pause();

// Resumes the application and refreshes the date.
esp_err_t mood_tracker_app_resume();

// Prepares the application for device deep sleep.
esp_err_t mood_tracker_app_prepare_power_sleep();

// Returns the inactivity timeout.
// Zero prevents automatic deep sleep.
uint32_t mood_tracker_app_power_sleep_timeout_ms();

// Navigates back to the daily check-in page.
// Used by the global application manager.
esp_err_t mood_tracker_app_return_to_today();

bool mood_tracker_app_take_launcher_request();
