#pragma once

#include "esp_err.h"

class Canvas;

esp_err_t habit_garden_app_start(Canvas &canvas);
esp_err_t habit_garden_app_pause();
esp_err_t habit_garden_app_resume();
