#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

constexpr size_t kHabitGardenCapacity = 4;
constexpr size_t kHabitGardenMaxNameLength = 20;
constexpr uint16_t kHabitGardenMaxBloomDays = 365;
constexpr size_t kHabitGardenBouquetCapacity = 24;

enum class HabitGardenPlant : uint8_t { Sunflower, Rose, Tulip, Count };
enum class HabitGardenStage : uint8_t { Seed, Sprout, LittlePlant, Bloom, FullGrowth };

struct HabitGardenHabit {
    std::array<char, kHabitGardenMaxNameLength + 1> name{};
    HabitGardenPlant plant = HabitGardenPlant::Sunflower;
    uint16_t bloom_days = 7;
    uint16_t completed_days = 0;
    uint32_t last_completed_day = 0;
};

struct HabitGardenBouquet {
    uint32_t month = 0;  // YYYYMM
    std::array<uint16_t, static_cast<size_t>(HabitGardenPlant::Count)> stems{};

    unsigned total() const;
};

struct HabitGardenState {
    std::array<HabitGardenHabit, kHabitGardenCapacity> habits{};
    HabitGardenBouquet current{};
    std::array<HabitGardenBouquet, kHabitGardenBouquetCapacity> bouquets{};
    uint8_t count = 0;
    uint8_t bouquet_count = 0;
};

enum class HabitGardenCheckIn {
    Recorded,
    AlreadyRecorded,
    InvalidHabit,
    InvalidDate,
    DateBeforeLastCheckIn,
};

bool habit_garden_plant(HabitGardenState &garden, std::string_view name,
                       uint16_t bloom_days, HabitGardenPlant plant);
bool habit_garden_advance_month(HabitGardenState &garden, uint32_t day_key);
HabitGardenCheckIn habit_garden_check_in(HabitGardenState &garden, size_t index,
                                        uint32_t day_key);
HabitGardenStage habit_garden_stage(const HabitGardenHabit &habit);
bool habit_garden_valid(const HabitGardenState &garden);
