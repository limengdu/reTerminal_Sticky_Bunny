#include <cassert>
#include <fstream>
#include <string>
#include <vector>

#include "canvas.h"
#include "habit_garden_pages.h"

namespace {
void preview(Canvas &canvas, const char *path)
{
    std::ofstream out(path, std::ios::binary);
    out << "P5\n" << canvas.width() << ' ' << canvas.height() << "\n255\n";
    for (int y = 0; y < canvas.height(); ++y) {
        for (int x = 0; x < canvas.width(); ++x) {
            out.put(static_cast<char>(static_cast<unsigned>(canvas.pixel_at(x, y)) * 85U));
        }
    }
    assert(out.good());
}

void exercise(Canvas &canvas)
{
    HabitGardenState garden;
    HabitGardenUi ui;
    const auto tap = [&](int x, int y) {
        return habit_garden_press(ui, garden, canvas.width(), canvas.height(), x, y);
    };
    assert(tap(40, canvas.height() - 50) == HabitGardenAction::Redraw);
    assert(ui.page == HabitGardenPage::Add);
    const int key = (canvas.width() - 40) / 10;
    assert(tap(22, 135) == HabitGardenAction::Redraw);
    assert(std::string(ui.name.data()) == "Q");
    assert(tap(21 + 9 * key, 210) == HabitGardenAction::Redraw);
    assert(tap(22, 135) == HabitGardenAction::Redraw);
    assert(std::string(ui.name.data()) == "Q1");
    assert(tap(21 + 8 * key, 210) == HabitGardenAction::Redraw);
    assert(std::string(ui.name.data()) == "Q");
    assert(tap(223, 300) == HabitGardenAction::Redraw && ui.bloom_days == 8);
    assert(tap(canvas.width() / 2, 375) == HabitGardenAction::Redraw &&
           ui.plant == HabitGardenPlant::Rose);
    assert(tap(canvas.width() - 30, 421) == HabitGardenAction::Save);
    assert(habit_garden_plant(garden, ui.name.data(), ui.bloom_days, ui.plant));

    ui.page = HabitGardenPage::Today;
    assert(tap(canvas.width() - 70, 145) == HabitGardenAction::CheckIn && ui.habit == 0);
    assert(tap(canvas.width() / 2, 70) == HabitGardenAction::Redraw);
    assert(ui.page == HabitGardenPage::Garden);
    assert(tap(canvas.width() - 75, 70) == HabitGardenAction::Redraw);
    assert(ui.page == HabitGardenPage::Bouquets);
    habit_garden_render(canvas, garden, ui, 20261214, nullptr);
}
}

int main()
{
    std::vector<uint8_t> pixels(480 * 800 / 4);
    Canvas canvas(800, 480, pixels.data(), pixels.size());
    exercise(canvas);
    canvas.set_rotation(CanvasRotation::Deg90Clockwise);
    exercise(canvas);

    HabitGardenState garden;
    HabitGardenUi ui;
    assert(habit_garden_plant(garden, "READ", 7, HabitGardenPlant::Rose));
    assert(habit_garden_plant(garden, "WALK", 10, HabitGardenPlant::Sunflower));
    assert(habit_garden_plant(garden, "STRETCH", 4, HabitGardenPlant::Tulip));
    for (uint32_t day = 20261118; day <= 20261130; ++day) {
        assert(habit_garden_check_in(garden, 0, day) == HabitGardenCheckIn::Recorded);
        if (day % 2 == 0) {
            assert(habit_garden_check_in(garden, 1, day) == HabitGardenCheckIn::Recorded);
        }
        if (day % 3 == 0) {
            assert(habit_garden_check_in(garden, 2, day) == HabitGardenCheckIn::Recorded);
        }
    }
    assert(habit_garden_advance_month(garden, 20261201));
    assert(habit_garden_check_in(garden, 0, 20261214) == HabitGardenCheckIn::Recorded);
    habit_garden_render(canvas, garden, ui, 20261214, nullptr);
    preview(canvas, "/tmp/sticky-habit-today.pgm");
    ui.page = HabitGardenPage::Garden;
    habit_garden_render(canvas, garden, ui, 20261214, nullptr);
    preview(canvas, "/tmp/sticky-habit-garden.pgm");
    ui.page = HabitGardenPage::Bouquets;
    habit_garden_render(canvas, garden, ui, 20261214, nullptr);
    preview(canvas, "/tmp/sticky-habit-bouquets.pgm");
    canvas.set_rotation(CanvasRotation::Deg0);
    habit_garden_render(canvas, garden, ui, 20261214, nullptr);
    assert(canvas.pixel_at(400, 20) == GrayLevel::White);
    // Artwork stays clear of the divider and the navigation area.
    assert(canvas.pixel_at(400, 360) == GrayLevel::White);
    assert(canvas.pixel_at(400, 423) == GrayLevel::White);
    preview(canvas, "/tmp/sticky-habit-bouquets-landscape.pgm");
    canvas.set_rotation(CanvasRotation::Deg90Clockwise);
    ui.page = HabitGardenPage::Add;
    habit_garden_render(canvas, garden, ui, 20261214, nullptr);
    preview(canvas, "/tmp/sticky-habit-add.pgm");
}
