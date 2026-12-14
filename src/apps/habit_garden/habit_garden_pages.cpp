#include "habit_garden_pages.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

#include "canvas.h"

namespace {
constexpr int kMargin = 20;
constexpr int kTabsY = 52;
constexpr int kRowY = 118;
constexpr int kRowHeight = 65;
constexpr int kKeyY = 130;
constexpr int kKeyHeight = 39;
constexpr char kLetters[] = "QWERTYUIOPASDFGHJKL ZXCVBNM-<~";
constexpr char kNumbers[] = "1234567890!@#$%&*() +/=.,:?_<~";
static_assert(sizeof(kLetters) == 31 && sizeof(kNumbers) == 31);
constexpr const char *kPlants[] = {"Sunflower", "Rose", "Tulip"};
constexpr const char *kStages[] = {"Seed", "Sprout", "Little plant", "Bloom", "Full growth"};
constexpr auto kBlack = GrayLevel::Black;
constexpr auto kWhite = GrayLevel::White;
constexpr auto kGray = GrayLevel::DarkGray;
constexpr auto kLight = GrayLevel::LightGray;

void button(Canvas &c, int x, int y, int width, int height, const char *text, bool active = false)
{
    if (active) {
        c.fill_rect(x, y, width, height, kBlack);
    } else {
        c.draw_rect(x, y, width, height);
    }
    const int text_width = static_cast<int>(std::strlen(text)) * 12;
    c.draw_text(x + (width - text_width) / 2, y + (height - 14) / 2, text, 2,
                active ? kWhite : kBlack);
}

void flower(Canvas &c, int x, int y, HabitGardenPlant plant)
{
    switch (plant) {
    case HabitGardenPlant::Sunflower:
        c.fill_circle(x, y - 6, 4);
        c.fill_circle(x - 6, y, 4);
        c.fill_circle(x + 6, y, 4);
        c.fill_circle(x, y + 6, 4);
        c.fill_circle(x, y, 6);
        c.fill_circle(x, y, 3, kWhite);
        break;
    case HabitGardenPlant::Rose:
        c.fill_circle(x, y, 9);
        c.draw_circle(x + 1, y - 1, 5, kWhite);
        c.draw_line(x - 2, y + 1, x + 3, y - 3, kWhite);
        break;
    case HabitGardenPlant::Tulip:
        c.fill_circle(x, y + 2, 8);
        c.fill_rect(x - 8, y - 7, 5, 9, kBlack);
        c.fill_rect(x + 4, y - 7, 5, 9, kBlack);
        c.fill_rect(x - 2, y - 9, 5, 12, kBlack);
        break;
    case HabitGardenPlant::Count:
        break;
    }
}

void growth(Canvas &c, int x, int y, const HabitGardenHabit &habit)
{
    const auto stage = habit_garden_stage(habit);
    c.draw_line(x - 15, y + 17, x + 15, y + 17);
    if (stage == HabitGardenStage::Seed) {
        c.fill_circle(x, y + 9, 3);
        return;
    }
    c.fill_rect(x - 1, y - 13, 3, 30, kBlack);
    c.fill_circle(x - 5, y + 3, 4);
    if (stage >= HabitGardenStage::LittlePlant) {
        c.fill_circle(x + 6, y - 4, 4);
    }
    if (stage >= HabitGardenStage::Bloom) {
        flower(c, x, y - 12, habit.plant);
    }
    if (stage == HabitGardenStage::FullGrowth) {
        c.fill_circle(x + 10, y + 10, 4);
    }
}

void render_add(Canvas &c, const HabitGardenUi &ui)
{
    const int width = c.width();
    const int key_width = (width - 2 * kMargin) / 10;
    c.draw_text(kMargin, 22, "Plant a habit", 4);
    c.draw_text(kMargin, 67, "Name", 2);
    c.draw_rect(kMargin, 91, width - 2 * kMargin, 32);
    c.draw_text(kMargin + 8, 100, ui.name.data(), 2);

    const char *keys = ui.numbers ? kNumbers : kLetters;
    for (int i = 0; i < 30; ++i) {
        const int x = kMargin + (i % 10) * key_width;
        const int y = kKeyY + (i / 10) * kKeyHeight;
        char key[] = {keys[i], '\0'};
        const char *label = i == 29 ? (ui.numbers ? "ABC" : "123") : key;
        if (key[0] == ' ') {
            label = "_";
        }
        button(c, x, y, key_width - 3, kKeyHeight - 4, label);
    }

    c.draw_text(kMargin, 262, "Completed days to bloom", 2);
    char days[8];
    std::snprintf(days, sizeof(days), "%u", static_cast<unsigned>(ui.bloom_days));
    button(c, kMargin, 286, 62, 34, "-10");
    button(c, kMargin + 68, 286, 54, 34, "-1");
    c.draw_text(kMargin + 141, 297, days, 2);
    button(c, kMargin + 191, 286, 54, 34, "+1");
    button(c, kMargin + 251, 286, 62, 34, "+10");

    const int choice = (width - 2 * kMargin) / 3;
    c.draw_text(kMargin, 335, "What will bloom?", 2);
    for (int i = 0; i < 3; ++i) {
        button(c, kMargin + i * choice, 361, choice - 4, 34, kPlants[i],
               static_cast<int>(ui.plant) == i);
    }
    button(c, kMargin, 406, 108, 36, "Cancel");
    button(c, width - kMargin - 108, 406, 108, 36, "Plant", true);
}

struct BouquetPoint {
    int x;
    int y;
};

class BouquetArt {
public:
    BouquetArt(Canvas &canvas, int top, int scale)
        : canvas_(canvas), top_(top), scale_(scale) {}

    void line(BouquetPoint start, BouquetPoint end, GrayLevel ink = kBlack)
    {
        canvas_.draw_line(x(start.x), y(start.y), x(end.x), y(end.y), ink);
    }

    void disc(BouquetPoint center, int radius, GrayLevel ink)
    {
        canvas_.fill_circle(x(center.x), y(center.y), radius * scale_ / 100, ink);
    }

    // Round each corner in screen coordinates before filling and outlining the shape.
    template <size_t Corners>
    void shape(const BouquetPoint (&vertices)[Corners], GrayLevel ink, int trim = 27)
    {
        constexpr int subdivisions = 4;
        constexpr int divisor = subdivisions * subdivisions;
        std::array<BouquetPoint, Corners * (subdivisions + 1)> outline{};
        size_t used = 0;
        for (size_t i = 0; i < Corners; ++i) {
            const auto corner = vertices[i];
            const BouquetPoint center{x(corner.x), y(corner.y)};
            const auto inset = [&](BouquetPoint neighbor) {
                return BouquetPoint{center.x + (x(neighbor.x) - center.x) * trim / 100,
                                    center.y + (y(neighbor.y) - center.y) * trim / 100};
            };
            const auto start = inset(vertices[(i + Corners - 1) % Corners]);
            const auto end = inset(vertices[(i + 1) % Corners]);
            for (int step = 0; step <= subdivisions; ++step) {
                const int rest = subdivisions - step;
                const int a = rest * rest;
                const int b = 2 * rest * step;
                const int c = step * step;
                outline[used++] = {(start.x * a + center.x * b + end.x * c + divisor / 2) / divisor,
                                   (start.y * a + center.y * b + end.y * c + divisor / 2) / divisor};
            }
        }

        int top = outline.front().y;
        int bottom = top;
        for (const auto point : outline) {
            top = std::min(top, point.y);
            bottom = std::max(bottom, point.y);
        }
        for (int row = top; row < bottom; ++row) {
            std::array<int, outline.size()> crossings{};
            size_t count = 0;
            auto start = outline.back();
            for (const auto end : outline) {
                if (row >= std::min(start.y, end.y) && row < std::max(start.y, end.y)) {
                    crossings[count++] = start.x + (row - start.y) * (end.x - start.x) / (end.y - start.y);
                }
                start = end;
            }
            std::sort(crossings.begin(), crossings.begin() + count);
            for (size_t i = 1; i < count; i += 2) {
                canvas_.draw_line(crossings[i - 1], row, crossings[i], row, ink);
            }
        }
        auto start = outline.back();
        for (const auto end : outline) {
            canvas_.draw_line(start.x, start.y, end.x, end.y);
            start = end;
        }
    }

    void stem(BouquetPoint head, int bend)
    {
        auto previous = head;
        for (int step = 1; step <= 64; ++step) {
            const auto point = stem_point(head, bend, step);
            const int radius = (2 + step / 22) * scale_ / 100;
            for (int offset = -radius; offset <= radius; ++offset) {
                canvas_.draw_line(x(previous.x) + offset, y(previous.y),
                                  x(point.x) + offset, y(point.y), kBlack);
            }
            previous = point;
        }
        previous = stem_point(head, bend, 8);
        for (int step = 9; step <= 52; ++step) {
            const auto point = stem_point(head, bend, step);
            line({previous.x - 1, previous.y}, {point.x - 1, point.y}, kGray);
            previous = point;
        }
    }

    static BouquetPoint stem_point(BouquetPoint head, int bend, int step)
    {
        constexpr int whole = 64;
        const int remaining = whole - step;
        const int start = remaining * remaining;
        const int middle = 2 * remaining * step;
        const int end = step * step;
        return {(head.x * start + (head.x * 4 / 5 + bend) * middle) / (whole * whole),
                (head.y * start + 135 * middle + 222 * end) / (whole * whole)};
    }

    void leaf(BouquetPoint base, int dx, int dy, GrayLevel ink)
    {
        const auto point = [=](int length, int side) {
            return BouquetPoint{base.x + (dx * length - dy * side) / 100,
                                base.y + (dy * length + dx * side) / 100};
        };
        shape({base, point(23, 9), point(49, 12), point(71, 10), point(92, 5),
               point(100, 0), point(91, -5), point(69, -11), point(46, -12),
               point(22, -9)}, ink, 46);
        line(point(5, 0), point(48, 2), kGray);
        line(point(48, 2), point(86, 0), kGray);
    }

    void blossom(BouquetPoint head, HabitGardenPlant plant)
    {
        const auto [x, y] = head;
        if (plant == HabitGardenPlant::Sunflower) {
            constexpr BouquetPoint petals[] = {
                {0, -13}, {8, -11}, {13, -4}, {13, 4}, {8, 11},
                {0, 13}, {-8, 11}, {-13, 4}, {-13, -4}, {-8, -11},
            };
            for (const auto p : petals) {
                disc({x + p.x, y + p.y}, 7, kBlack);
                disc({x + p.x, y + p.y}, 5, kWhite);
            }
            disc(head, 11, kBlack);
            disc(head, 8, kGray);
            for (int dy = -4; dy <= 4; dy += 4) {
                disc({x + dy / 2 - 3, y + dy}, 1, kWhite);
                disc({x + dy / 2 + 3, y + dy}, 1, kWhite);
            }
        } else if (plant == HabitGardenPlant::Rose) {
            disc({x - 6, y + 3}, 13, kBlack);
            disc({x + 7, y + 1}, 13, kBlack);
            disc({x, y - 5}, 13, kBlack);
            disc({x - 5, y + 3}, 11, kLight);
            disc({x + 6, y + 2}, 10, kWhite);
            disc({x, y - 5}, 10, kLight);
            disc({x - 2, y - 4}, 7, kBlack);
            disc({x - 1, y - 5}, 5, kWhite);
            disc({x + 1, y - 5}, 2, kGray);
            line({x - 12, y + 4}, {x - 4, y + 8}, kGray);
            line({x - 4, y + 8}, {x + 6, y + 6}, kGray);
        } else {
            shape({{x - 15, y - 13}, {x - 5, y - 7}, {x, y - 17},
                   {x + 7, y - 7}, {x + 15, y - 13}, {x + 13, y + 5},
                   {x + 6, y + 13}, {x - 6, y + 13}, {x - 13, y + 5}}, kLight);
            shape({{x - 14, y - 11}, {x - 4, y - 5}, {x + 2, y + 2},
                   {x + 7, y + 12}, {x - 6, y + 13}, {x - 13, y + 5}}, kGray);
            line({x + 12, y - 8}, {x + 4, y + 4}, kWhite);
        }
    }

    void wrapping_back()
    {
        // The stems are drawn over this inner pocket and under the front lip.
        shape({{-97, 118}, {-78, 99}, {-44, 91}, {0, 94}, {43, 89},
               {77, 97}, {96, 115}, {75, 151}, {0, 172}, {-75, 151}}, kWhite, 39);
        shape({{-92, 119}, {-66, 107}, {-30, 104}, {0, 106}, {40, 102},
               {70, 105}, {92, 116}, {75, 150}, {0, 167}, {-75, 150}}, kLight, 40);
    }

    void wrapping_front()
    {
        shape({{-97, 118}, {-75, 133}, {-40, 145}, {0, 154}, {38, 144},
               {71, 130}, {96, 115}, {65, 171}, {22, 234}, {36, 254},
               {-24, 268}, {-25, 234}, {-67, 167}}, kWhite, 32);
        shape({{-94, 121}, {-72, 136}, {-38, 148}, {0, 155},
               {-20, 169}, {-49, 160}, {-67, 150}}, kLight, 39);
        shape({{91, 120}, {65, 135}, {37, 146}, {0, 155},
               {-20, 169}, {31, 159}, {61, 147}}, kLight, 39);
        line({-73, 147}, {-34, 206}, kGray);
        line({70, 146}, {25, 201}, kGray);
        line({-57, 178}, {-38, 200}, kLight);
        line({62, 155}, {33, 188}, kLight);
        line({-15, 244}, {-12, 258}, kGray);
        line({9, 244}, {16, 253}, kGray);

        shape({{-4, 225}, {-16, 240}, {-44, 260}, {-36, 244}, {-47, 242},
               {-23, 229}}, kLight);
        shape({{2, 226}, {20, 236}, {40, 260}, {24, 254}, {21, 264}, {11, 243}}, kWhite);
        shape({{-3, 226}, {-24, 210}, {-42, 209}, {-46, 218}, {-42, 228},
               {-25, 234}, {-7, 232}}, kWhite, 44);
        shape({{3, 226}, {22, 211}, {41, 207}, {47, 215}, {43, 227},
               {24, 233}, {5, 231}}, kWhite, 44);
        line({-33, 219}, {-10, 227}, kGray);
        line({33, 218}, {10, 226}, kGray);
        disc({0, 226}, 7, kBlack);
        disc({0, 225}, 4, kLight);
    }

private:
    int x(int value) const { return canvas_.width() / 2 + value * scale_ / 100; }
    int y(int value) const { return top_ + value * scale_ / 100; }

    Canvas &canvas_;
    int top_;
    int scale_;
};

void illustration(Canvas &canvas, const HabitGardenBouquet &bouquet, int top, int scale)
{
    constexpr BouquetPoint slots[] = {
        {0, 49}, {-39, 68}, {37, 69}, {-68, 51}, {67, 46}, {6, 14},
        {-30, 21}, {34, 19}, {-88, 85}, {88, 79}, {-76, 15}, {71, 12},
    };
    constexpr size_t capacity = std::size(slots);
    std::array<HabitGardenPlant, capacity> plants{};
    auto remaining = bouquet.stems;
    const unsigned total = bouquet.total();
    const unsigned count = std::min<unsigned>(capacity, total <= 4 ? total : 4 + (total + 5) / 6);

    // Every harvested variety gets a head before filling out the arrangement.
    size_t placed = 0;
    for (size_t type = 0; type < remaining.size() && placed < count; ++type) {
        if (remaining[type]) {
            --remaining[type];
            plants[placed++] = static_cast<HabitGardenPlant>(type);
        }
    }
    while (placed < count) {
        const auto most = std::max_element(remaining.begin(), remaining.end());
        plants[placed++] = static_cast<HabitGardenPlant>(most - remaining.begin());
        --*most;
    }

    BouquetArt art(canvas, top, scale);
    art.wrapping_back();
    for (size_t i = 0; i < count; ++i) {
        const auto head = slots[i];
        art.stem(head, i % 2 == 0 ? 11 : -11);
    }
    for (size_t i = 0; i < count; ++i) {
        const auto head = slots[i];
        const int bend = i % 2 == 0 ? 11 : -11;
        const int side = head.x == 0 ? 1 : (head.x < 0 ? -1 : 1);
        const auto base = BouquetArt::stem_point(head, bend, 16 + 3 * static_cast<int>(i % 3));
        art.leaf(base, side * (21 + static_cast<int>(i % 3) * 4), -19, kWhite);
        if (i < 3) {
            const auto lower = BouquetArt::stem_point(head, bend, 28);
            art.leaf(lower, -side * 22, -15, kLight);
        }
    }
    art.wrapping_front();
    for (size_t i = count; i > 0; --i) {
        art.blossom(slots[i - 1], plants[i - 1]);
    }
}

void centered(Canvas &canvas, int y, const char *text, int scale, GrayLevel ink = kBlack)
{
    const int width = static_cast<int>(std::strlen(text)) * 6 * scale - scale;
    canvas.draw_text((canvas.width() - width) / 2, y, text, scale, ink);
}

void render_bouquet(Canvas &c, const HabitGardenState &garden, size_t index)
{
    if (garden.bouquet_count == 0) {
        centered(c, 146, "No bouquets yet", 3);
        centered(c, 183, "A new month harvests your check-ins.", 2, kGray);
        return;
    }

    constexpr const char *months[] = {"January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"};
    const auto &bouquet = garden.bouquets[index];
    const bool portrait = c.height() > c.width();
    const int card_width = std::min<int>(c.width() - 2 * kMargin, 480);
    const int left = (c.width() - card_width) / 2;
    const int bottom = portrait ? 655 : 410;
    c.draw_rect(left, 106, card_width, bottom - 106, kLight);
    c.draw_rect(left + 5, 111, card_width - 10, bottom - 116, kBlack);

    char title[26];
    const unsigned month = bouquet.month % 100U;
    std::snprintf(title, sizeof(title), "%s %u", months[month - 1],
                  static_cast<unsigned>(bouquet.month / 100U));
    centered(c, 126, title, 3);
    char summary[32];
    const unsigned total = bouquet.total();
    std::snprintf(summary, sizeof(summary), "%u %s", total, total == 1 ? "stem" : "stems");
    centered(c, 155, summary, 2, kGray);
    illustration(c, bouquet, portrait ? 198 : 178, portrait ? 143 : 66);

    const int legend_y = bottom - 40;
    const int column_width = (card_width - 32) / 3;
    c.draw_line(left + 20, legend_y - 8, left + card_width - 21, legend_y - 8, kLight);
    for (size_t type = 0; type < bouquet.stems.size(); ++type) {
        const int center = left + 16 + column_width * static_cast<int>(type) + column_width / 2;
        const int name_width = static_cast<int>(std::strlen(kPlants[type])) * 12;
        c.draw_text(center - name_width / 2, legend_y, kPlants[type], 2);
        char stems[8];
        std::snprintf(stems, sizeof(stems), "%u", static_cast<unsigned>(bouquet.stems[type]));
        c.draw_text(center - static_cast<int>(std::strlen(stems)) * 6, legend_y + 17, stems, 2, kGray);
    }
    if (index + 1 < garden.bouquet_count) {
        button(c, kMargin, c.height() - 63, 96, 38, "Older");
    }
    if (index > 0) {
        button(c, c.width() - kMargin - 96, c.height() - 63, 96, 38, "Newer");
    }
}
}

void habit_garden_render(Canvas &c, const HabitGardenState &garden, const HabitGardenUi &ui,
                         uint32_t today, const char *notice)
{
    c.clear();
    if (ui.page == HabitGardenPage::Add) {
        render_add(c, ui);
        if (notice) {
            c.draw_text(kMargin, 452, notice, 2, kGray);
        }
        return;
    }

    c.draw_text(kMargin, 16, "Habit Garden", 4);
    const int tab = (c.width() - 2 * kMargin) / 3;
    button(c, kMargin, kTabsY, tab - 3, 38, "Today", ui.page == HabitGardenPage::Today);
    button(c, kMargin + tab, kTabsY, tab - 3, 38, "Garden", ui.page == HabitGardenPage::Garden);
    button(c, kMargin + 2 * tab, kTabsY, tab - 3, 38, "Bouquets", ui.page == HabitGardenPage::Bouquets);
    if (ui.page == HabitGardenPage::Bouquets) {
        render_bouquet(c, garden, ui.bouquet);
    } else {
        char subtitle[24];
        if (ui.page == HabitGardenPage::Garden) {
            std::snprintf(subtitle, sizeof(subtitle), "%u stems this month", garden.current.total());
        } else {
            unsigned checked = 0;
            for (size_t i = 0; i < garden.count; ++i) {
                checked += today != 0 && garden.habits[i].last_completed_day == today;
            }
            std::snprintf(subtitle, sizeof(subtitle), "%u of %u done", checked,
                          static_cast<unsigned>(garden.count));
        }
        c.draw_text(kMargin, 98, subtitle, 2, kGray);
        for (size_t i = 0; i < garden.count; ++i) {
            const auto &habit = garden.habits[i];
            const bool today_page = ui.page == HabitGardenPage::Today;
            const bool done = today != 0 && habit.last_completed_day == today;
            const int y = kRowY + static_cast<int>(i) * kRowHeight;
            c.draw_rect(kMargin, y, c.width() - 2 * kMargin, kRowHeight - 5);
            growth(c, kMargin + 30, y + 31, habit);
            c.draw_text(kMargin + 60, y + 8, habit.name.data(), 2);
            char status[35];
            if (habit.completed_days < habit.bloom_days) {
                std::snprintf(status, sizeof(status), "%s  %u/%u",
                              kPlants[static_cast<size_t>(habit.plant)],
                              static_cast<unsigned>(habit.completed_days), static_cast<unsigned>(habit.bloom_days));
            } else {
                std::snprintf(status, sizeof(status), "%s  %u days",
                              kStages[static_cast<size_t>(habit_garden_stage(habit))],
                              static_cast<unsigned>(habit.completed_days));
            }
            c.draw_text(kMargin + 60, y + 27, status, 2, kGray);
            const unsigned steps = std::min<unsigned>(14, 14U * habit.completed_days / habit.bloom_days);
            for (unsigned j = 0; j < 14; ++j) {
                c.fill_rect(kMargin + 60 + static_cast<int>(j) * 10, y + 46, 7, 3, j < steps ? kBlack : kLight);
            }
            if (today_page) {
                button(c, c.width() - kMargin - 78, y + 12, 65, 34, done ? "Done" : "Mark", done);
            }
        }
        if (garden.count < garden.habits.size()) {
            button(c, kMargin, c.height() - 63, c.width() - 2 * kMargin, 38, "+ Plant a habit");
        }
    }

    if (notice) {
        c.draw_text(kMargin, c.height() - 18, notice, 2, kGray);
    }
}

HabitGardenAction habit_garden_press(HabitGardenUi &ui, const HabitGardenState &garden,
                                     int width, int height, int x, int y)
{
    if (x < kMargin || x >= width - kMargin) {
        return HabitGardenAction::None;
    }
    if (ui.page == HabitGardenPage::Add) {
        if (y >= kKeyY && y < kKeyY + 3 * kKeyHeight) {
            const int key_width = (width - 2 * kMargin) / 10;
            const int col = (x - kMargin) / key_width;
            if (col >= 10) {
                return HabitGardenAction::None;
            }
            const int index = (y - kKeyY) / kKeyHeight * 10 + col;
            const auto len = std::strlen(ui.name.data());
            if (index == 29) {
                ui.numbers = !ui.numbers;
            } else {
                const char key = (ui.numbers ? kNumbers : kLetters)[index];
                if (key == '<' && len > 0) {
                    ui.name[len - 1] = '\0';
                } else if (key != '<' && len < kHabitGardenMaxNameLength) {
                    ui.name[len] = key;
                }
            }
        } else if (y >= 286 && y < 320) {
            const int offset = x - kMargin;
            const int delta = offset < 62 ? -10 : offset >= 68 && offset < 122 ? -1 :
                offset >= 191 && offset < 245 ? 1 : offset >= 251 && offset < 313 ? 10 : 0;
            ui.bloom_days = static_cast<uint16_t>(std::clamp<int>(ui.bloom_days + delta, 1, kHabitGardenMaxBloomDays));
        } else if (y >= 361 && y < 395) {
            const int choice = std::min(2, (x - kMargin) / ((width - 2 * kMargin) / 3));
            ui.plant = static_cast<HabitGardenPlant>(choice);
        } else if (y >= 406 && y < 442 && x < kMargin + 108) {
            ui.page = HabitGardenPage::Today;
        } else if (y >= 406 && y < 442 && x >= width - kMargin - 108) {
            return HabitGardenAction::Save;
        } else {
            return HabitGardenAction::None;
        }
        return HabitGardenAction::Redraw;
    }

    if (y >= kTabsY && y < kTabsY + 38) {
        const int tab = std::min(2, (x - kMargin) / ((width - 2 * kMargin) / 3));
        ui.page = static_cast<HabitGardenPage>(tab);
        return HabitGardenAction::Redraw;
    }
    if (y >= height - 63 && y < height - 25) {
        if (ui.page == HabitGardenPage::Bouquets) {
            if (x < kMargin + 96 && ui.bouquet + 1 < garden.bouquet_count) {
                ++ui.bouquet;
            } else if (x >= width - kMargin - 96 && ui.bouquet > 0) {
                --ui.bouquet;
            } else {
                return HabitGardenAction::None;
            }
        } else if (garden.count < garden.habits.size()) {
            ui = {};
            ui.page = HabitGardenPage::Add;
        } else {
            return HabitGardenAction::None;
        }
        return HabitGardenAction::Redraw;
    }
    if (ui.page == HabitGardenPage::Today && y >= kRowY && x >= width - kMargin - 78) {
        const int offset = y - kRowY;
        const size_t index = offset / kRowHeight;
        if (index < garden.count && offset % kRowHeight >= 12 && offset % kRowHeight < 46) {
            ui.habit = index;
            return HabitGardenAction::CheckIn;
        }
    }
    return HabitGardenAction::None;
}
