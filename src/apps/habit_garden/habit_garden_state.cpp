#include "habit_garden_state.h"

#include <algorithm>
#include <limits>
#include <numeric>

#include "mood_tracker_state.h"

namespace {
bool valid_name(std::string_view name)
{
    return !name.empty() && name.size() <= kHabitGardenMaxNameLength &&
           name.front() != ' ' && name.back() != ' ' &&
           std::all_of(name.begin(), name.end(), [](char c) { return c >= ' ' && c <= '~'; });
}

bool valid_plant(HabitGardenPlant plant, uint16_t days)
{
    return plant < HabitGardenPlant::Count && days >= 1 && days <= kHabitGardenMaxBloomDays;
}

bool valid_month(const HabitGardenBouquet &bouquet)
{
    return bouquet.month >= 197001U && bouquet.month <= 999912U &&
           mood_tracker_is_valid_date(bouquet.month * 100U + 1U) &&
           bouquet.total() <= kHabitGardenCapacity * 31U;
}
}

unsigned HabitGardenBouquet::total() const
{
    return std::accumulate(stems.begin(), stems.end(), 0U);
}

bool habit_garden_plant(HabitGardenState &garden, std::string_view name,
                       uint16_t bloom_days, HabitGardenPlant plant)
{
    const size_t first = name.find_first_not_of(' ');
    if (garden.count >= garden.habits.size() || first == std::string_view::npos ||
        !valid_plant(plant, bloom_days)) {
        return false;
    }
    name = name.substr(first, name.find_last_not_of(' ') - first + 1);
    if (!valid_name(name)) {
        return false;
    }
    for (size_t i = 0; i < garden.count; ++i) {
        if (name == garden.habits[i].name.data()) {
            return false;
        }
    }

    HabitGardenHabit habit;
    std::copy(name.begin(), name.end(), habit.name.begin());
    habit.bloom_days = bloom_days;
    habit.plant = plant;
    garden.habits[garden.count++] = habit;
    return true;
}

bool habit_garden_advance_month(HabitGardenState &garden, uint32_t day_key)
{
    if (!mood_tracker_is_valid_date(day_key) || day_key / 100U <= garden.current.month) {
        return false;
    }
    if (garden.current.total() != 0) {
        if (garden.bouquet_count < garden.bouquets.size()) {
            ++garden.bouquet_count;
        }
        std::move_backward(garden.bouquets.begin(),
                           garden.bouquets.begin() + garden.bouquet_count - 1,
                           garden.bouquets.begin() + garden.bouquet_count);
        garden.bouquets[0] = garden.current;
    }

    garden.current = {};
    garden.current.month = day_key / 100U;
    return true;
}

HabitGardenCheckIn habit_garden_check_in(HabitGardenState &garden, size_t index,
                                        uint32_t day_key)
{
    if (index >= garden.count || index >= garden.habits.size()) {
        return HabitGardenCheckIn::InvalidHabit;
    }
    if (!mood_tracker_is_valid_date(day_key)) {
        return HabitGardenCheckIn::InvalidDate;
    }

    auto &habit = garden.habits[index];
    if (day_key / 100U < garden.current.month || day_key < habit.last_completed_day) {
        return HabitGardenCheckIn::DateBeforeLastCheckIn;
    }
    if (day_key == habit.last_completed_day) {
        return HabitGardenCheckIn::AlreadyRecorded;
    }
    habit_garden_advance_month(garden, day_key);
    habit.last_completed_day = day_key;
    if (habit.completed_days < std::numeric_limits<uint16_t>::max()) {
        ++habit.completed_days;
    }
    ++garden.current.stems[static_cast<size_t>(habit.plant)];
    return HabitGardenCheckIn::Recorded;
}

HabitGardenStage habit_garden_stage(const HabitGardenHabit &habit)
{
    const unsigned done = habit.completed_days;
    if (!done) {
        return HabitGardenStage::Seed;
    }
    if (done >= 2U * habit.bloom_days) {
        return HabitGardenStage::FullGrowth;
    }
    if (done >= habit.bloom_days) {
        return HabitGardenStage::Bloom;
    }
    return done * 2U >= habit.bloom_days ? HabitGardenStage::LittlePlant : HabitGardenStage::Sprout;
}

bool habit_garden_valid(const HabitGardenState &garden)
{
    if (garden.count > garden.habits.size() || garden.bouquet_count > garden.bouquets.size() ||
        (garden.current.month ? !valid_month(garden.current)
                              : garden.current.total() != 0 || garden.bouquet_count != 0)) {
        return false;
    }

    for (size_t i = 0; i < garden.count; ++i) {
        const auto &habit = garden.habits[i];
        const auto end = std::find(habit.name.begin(), habit.name.end(), '\0');
        const std::string_view name(habit.name.data(), end - habit.name.begin());
        if (!valid_name(name) || !valid_plant(habit.plant, habit.bloom_days) ||
            (habit.completed_days == 0 ? habit.last_completed_day != 0 :
                !mood_tracker_is_valid_date(habit.last_completed_day) ||
                habit.last_completed_day / 100U > garden.current.month)) {
            return false;
        }
    }

    uint32_t previous = garden.current.month;
    for (size_t i = 0; i < garden.bouquet_count; ++i) {
        const auto &bouquet = garden.bouquets[i];
        if (!valid_month(bouquet) || bouquet.total() == 0 || bouquet.month >= previous) {
            return false;
        }
        previous = bouquet.month;
    }
    return true;
}
