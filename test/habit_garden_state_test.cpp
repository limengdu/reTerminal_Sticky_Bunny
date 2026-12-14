#include <cassert>
#include <string_view>

#include "habit_garden_state.h"

int main()
{
    HabitGardenState garden;
    assert(habit_garden_valid(garden));
    assert(!habit_garden_plant(garden, "   ", 7, HabitGardenPlant::Sunflower));
    assert(!habit_garden_plant(garden, "Read", 0, HabitGardenPlant::Sunflower));
    assert(!habit_garden_plant(garden, "Read", 366, HabitGardenPlant::Sunflower));
    assert(!habit_garden_plant(garden, "Read", 3, HabitGardenPlant::Count));
    assert(habit_garden_plant(garden, "  Read  ", 3, HabitGardenPlant::Rose));
    assert(std::string_view(garden.habits[0].name.data()) == "Read");
    assert(!habit_garden_plant(garden, "Read", 5, HabitGardenPlant::Tulip));
    assert(habit_garden_plant(garden, "Walk", 1, HabitGardenPlant::Tulip));
    assert(habit_garden_plant(garden, "Stretch", 14, HabitGardenPlant::Sunflower));
    assert(habit_garden_plant(garden, "Water", 100, HabitGardenPlant::Sunflower));
    assert(!habit_garden_plant(garden, "Meditate", 7, HabitGardenPlant::Sunflower));

    assert(habit_garden_check_in(garden, 4, 20280227) == HabitGardenCheckIn::InvalidHabit);
    assert(habit_garden_check_in(garden, 0, 0) == HabitGardenCheckIn::InvalidDate);
    assert(habit_garden_check_in(garden, 0, 20270229) == HabitGardenCheckIn::InvalidDate);

    auto &rose = garden.habits[0];
    assert(habit_garden_stage(rose) == HabitGardenStage::Seed);
    assert(habit_garden_check_in(garden, 0, 20280225) == HabitGardenCheckIn::Recorded);
    assert(habit_garden_stage(rose) == HabitGardenStage::Sprout);
    assert(habit_garden_check_in(garden, 0, 20280225) == HabitGardenCheckIn::AlreadyRecorded);
    assert(habit_garden_check_in(garden, 0, 20280224) == HabitGardenCheckIn::DateBeforeLastCheckIn);
    assert(habit_garden_check_in(garden, 0, 20280229) == HabitGardenCheckIn::Recorded);
    assert(habit_garden_stage(rose) == HabitGardenStage::LittlePlant);
    assert(habit_garden_check_in(garden, 1, 20280229) == HabitGardenCheckIn::Recorded);
    assert(habit_garden_stage(garden.habits[1]) == HabitGardenStage::Bloom);
    assert(garden.current.month == 202802 && garden.current.total() == 3);

    assert(habit_garden_check_in(garden, 0, 20280303) == HabitGardenCheckIn::Recorded);
    assert(rose.completed_days == 3 && habit_garden_stage(rose) == HabitGardenStage::Bloom);
    assert(garden.current.total() == 1 && garden.bouquet_count == 1);
    assert(garden.bouquets[0].month == 202802 && garden.bouquets[0].total() == 3);
    assert((garden.bouquets[0].stems == std::array<uint16_t, 3>{0, 2, 1}));
    assert(!habit_garden_advance_month(garden, 20280331));
    assert(!habit_garden_advance_month(garden, 20280229));
    assert(habit_garden_check_in(garden, 2, 20280229) == HabitGardenCheckIn::DateBeforeLastCheckIn);

    assert(habit_garden_advance_month(garden, 20290101));
    assert(garden.bouquet_count == 2 && garden.bouquets[0].month == 202803);
    assert(habit_garden_advance_month(garden, 20290201));
    assert(garden.bouquet_count == 2);
    assert(rose.completed_days == 3);
    assert(habit_garden_valid(garden));
    auto damaged = garden;
    damaged.bouquets[1].month = damaged.bouquets[0].month;
    assert(!habit_garden_valid(damaged));

    for (uint32_t year = 2029; year < 2032; ++year) {
        for (uint32_t month = 1; month <= 12; ++month) {
            if (year == 2029 && month < 2) {
                continue;
            }
            assert(habit_garden_check_in(garden, 2, year * 10000 + month * 100 + 1) ==
                   HabitGardenCheckIn::Recorded);
        }
    }
    assert(habit_garden_advance_month(garden, 20320101));
    assert(garden.bouquet_count == kHabitGardenBouquetCapacity);
    assert(garden.bouquets.front().month == 203112);
    assert(garden.bouquets.back().month == 203001);
    assert(habit_garden_valid(garden));
}
