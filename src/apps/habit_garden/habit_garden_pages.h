#pragma once

#include "habit_garden_state.h"

class Canvas;

enum class HabitGardenPage { Today, Garden, Bouquets, Add };
enum class HabitGardenAction { None, Save, CheckIn, Redraw };

struct HabitGardenUi {
    HabitGardenPage page = HabitGardenPage::Today;
    std::array<char, kHabitGardenMaxNameLength + 1> name{};
    uint16_t bloom_days = 7;
    HabitGardenPlant plant = HabitGardenPlant::Sunflower;
    size_t bouquet = 0;
    size_t habit = 0;
    bool numbers = false;
};

void habit_garden_render(Canvas &canvas, const HabitGardenState &garden,
                         const HabitGardenUi &ui, uint32_t today, const char *notice);
HabitGardenAction habit_garden_press(HabitGardenUi &ui, const HabitGardenState &garden,
                                     int width, int height, int x, int y);
