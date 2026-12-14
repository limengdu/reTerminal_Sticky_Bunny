
#include "mood_tracker_pages.h"

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstring>

namespace {

// ======================================================
// DISPLAY CONFIGURATION
// ======================================================

constexpr int kScreenWidth = 480;
constexpr int kScreenHeight = 800;

constexpr GrayLevel kBlack = GrayLevel::Black;
constexpr GrayLevel kWhite = GrayLevel::White;
constexpr GrayLevel kGray = GrayLevel::DarkGray;
constexpr GrayLevel kLightGray = GrayLevel::LightGray;

// ======================================================
// TOUCH AND LAYOUT RECTANGLES
// ======================================================

struct Rect {

    int x;
    int y;
    int width;
    int height;

    bool contains(int px, int py) const
    {
        return px >= x &&
               py >= y &&
               px < x + width &&
               py < y + height;
    }
};

// Header

constexpr Rect kBackRect = {
    0, 0, 70, 80
};

// Mood choices

constexpr Rect kMoodRects[] = {
    {10, 178, 88, 128},
    {103, 178, 88, 128},
    {196, 178, 88, 128},
    {289, 178, 88, 128},
    {382, 178, 88, 128}
};

// Physical energy

constexpr Rect kEnergyRects[] = {
    {20, 382, 140, 62},
    {170, 382, 140, 62},
    {320, 382, 140, 62}
};

constexpr Rect kEnergyClearRect = {
    180, 453, 120, 35
};

// Daily check-in controls

constexpr Rect kHolisticRect = {
    20, 504, 440, 58
};

constexpr Rect kActivitiesRect = {
    20, 575, 440, 58
};

constexpr Rect kSaveRect = {
    20, 647, 440, 60
};

// Holistic questions

constexpr Rect kClarityRects[] = {
    {20, 180, 140, 65},
    {170, 180, 140, 65},
    {320, 180, 140, 65}
};

constexpr Rect kPeaceRects[] = {
    {20, 330, 140, 65},
    {170, 330, 140, 65},
    {320, 330, 140, 65}
};

constexpr Rect kSleepRects[] = {
    {20, 480, 140, 65},
    {170, 480, 140, 65},
    {320, 480, 140, 65}
};

constexpr Rect kClaritySkipRect = {
    180, 255, 120, 35
};

constexpr Rect kPeaceSkipRect = {
    180, 405, 120, 35
};

constexpr Rect kSleepSkipRect = {
    180, 555, 120, 35
};

constexpr Rect kHolisticActivitiesRect = {
    20, 620, 440, 56
};

constexpr Rect kHolisticDoneRect = {
    20, 690, 440, 58
};

// Activity selection

constexpr Rect kActivityRects[] = {
    {20, 160, 140, 104},
    {170, 160, 140, 104},
    {320, 160, 140, 104},

    {20, 274, 140, 104},
    {170, 274, 140, 104},
    {320, 274, 140, 104},

    {20, 388, 140, 104},
    {170, 388, 140, 104},
    {320, 388, 140, 104},

    {20, 502, 140, 104},
    {170, 502, 140, 104},
    {320, 502, 140, 104}
};

constexpr Rect kActivitiesDoneRect = {
    20, 690, 440, 58
};

// Main navigation

constexpr Rect kTodayTab = {
    0, 744, 160, 56
};

constexpr Rect kHistoryTab = {
    160, 744, 160, 56
};

constexpr Rect kInsightsTab = {
    320, 744, 160, 56
};

// Future history navigation

constexpr Rect kPreviousMonthRect = {
    15, 100, 65, 65
};

constexpr Rect kNextMonthRect = {
    400, 100, 65, 65
};

// Future statistics period controls

constexpr Rect kPeriodRects[] = {
    {15, 105, 105, 50},
    {130, 105, 105, 50},
    {245, 105, 105, 50},
    {360, 105, 105, 50}
};

// ======================================================
// DATA MAPPING TABLES
// ======================================================

constexpr MoodLevel kMoodValues[] = {
    MoodLevel::Difficult,
    MoodLevel::Low,
    MoodLevel::Okay,
    MoodLevel::Good,
    MoodLevel::Amazing
};

constexpr MoodTrackerAction kMoodActions[] = {
    MoodTrackerAction::MoodDifficult,
    MoodTrackerAction::MoodLow,
    MoodTrackerAction::MoodOkay,
    MoodTrackerAction::MoodGood,
    MoodTrackerAction::MoodAmazing
};

constexpr EnergyLevel kEnergyValues[] = {
    EnergyLevel::Low,
    EnergyLevel::Balanced,
    EnergyLevel::High
};

constexpr MoodTrackerAction kEnergyActions[] = {
    MoodTrackerAction::EnergyLow,
    MoodTrackerAction::EnergyBalanced,
    MoodTrackerAction::EnergyHigh
};

constexpr MentalClarity kClarityValues[] = {
    MentalClarity::Cloudy,
    MentalClarity::Normal,
    MentalClarity::Clear
};

constexpr MoodTrackerAction kClarityActions[] = {
    MoodTrackerAction::ClarityCloudy,
    MoodTrackerAction::ClarityNormal,
    MoodTrackerAction::ClarityClear
};

constexpr InnerPeace kPeaceValues[] = {
    InnerPeace::Restless,
    InnerPeace::Balanced,
    InnerPeace::Calm
};

constexpr MoodTrackerAction kPeaceActions[] = {
    MoodTrackerAction::PeaceRestless,
    MoodTrackerAction::PeaceBalanced,
    MoodTrackerAction::PeaceCalm
};

constexpr SleepQuality kSleepValues[] = {
    SleepQuality::Poor,
    SleepQuality::Okay,
    SleepQuality::Restful
};

constexpr MoodTrackerAction kSleepActions[] = {
    MoodTrackerAction::SleepPoor,
    MoodTrackerAction::SleepOkay,
    MoodTrackerAction::SleepRestful
};

constexpr MoodActivity kActivityValues[] = {
    MoodActivity::Work,
    MoodActivity::Exercise,
    MoodActivity::Nature,
    MoodActivity::Meditation,
    MoodActivity::Family,
    MoodActivity::Friends,
    MoodActivity::Creativity,
    MoodActivity::Music,
    MoodActivity::Relaxation,
    MoodActivity::Travel,
    MoodActivity::SelfCare,
    MoodActivity::Spirituality
};

constexpr MoodTrackerAction kActivityActions[] = {
    MoodTrackerAction::ActivityWork,
    MoodTrackerAction::ActivityExercise,
    MoodTrackerAction::ActivityNature,
    MoodTrackerAction::ActivityMeditation,
    MoodTrackerAction::ActivityFamily,
    MoodTrackerAction::ActivityFriends,
    MoodTrackerAction::ActivityCreativity,
    MoodTrackerAction::ActivityMusic,
    MoodTrackerAction::ActivityRelaxation,
    MoodTrackerAction::ActivityTravel,
    MoodTrackerAction::ActivitySelfCare,
    MoodTrackerAction::ActivitySpirituality
};

constexpr MoodTrackerPeriod kPeriodValues[] = {
    MoodTrackerPeriod::Week,
    MoodTrackerPeriod::Month,
    MoodTrackerPeriod::Year,
    MoodTrackerPeriod::AllTime
};

constexpr MoodTrackerAction kPeriodActions[] = {
    MoodTrackerAction::PeriodWeek,
    MoodTrackerAction::PeriodMonth,
    MoodTrackerAction::PeriodYear,
    MoodTrackerAction::PeriodAllTime
};

// ======================================================
// GENERIC TEXT HELPERS
// ======================================================

int text_width(
    const char *text,
    int scale)
{
    if (text == nullptr ||
        text[0] == '\0') {

        return 0;
    }

    return
        (static_cast<int>(std::strlen(text)) * 6 - 1)
        * scale;
}

uint8_t fit_text(
    const char *text,
    int maximum_width,
    uint8_t maximum_scale)
{
    uint8_t scale = maximum_scale;

    while (scale > 1U &&
           text_width(text, scale) >
               maximum_width) {

        --scale;
    }

    return scale;
}

void draw_centered(
    Canvas &canvas,
    int y,
    const char *text,
    uint8_t scale,
    GrayLevel color = kBlack)
{
    const int x =
        (kScreenWidth -
         text_width(text, scale)) / 2;

    canvas.draw_text(
        x, y, text, scale, color);
}

void draw_centered_in_rect(
    Canvas &canvas,
    const Rect &rect,
    const char *text,
    uint8_t maximum_scale,
    GrayLevel color = kBlack)
{
    const uint8_t scale =
        fit_text(
            text,
            rect.width - 12,
            maximum_scale);

    const int x =
        rect.x +
        (rect.width -
         text_width(text, scale)) / 2;

    const int y =
        rect.y +
        (rect.height -
         7 * scale) / 2;

    canvas.draw_text(
        x, y, text, scale, color);
}

// ======================================================
// UI PRIMITIVES
// ======================================================

void begin_page(Canvas &canvas)
{
    canvas.set_rotation(
        CanvasRotation::Deg90CounterClockwise);

    canvas.clear(kWhite);
}

void draw_divider(
    Canvas &canvas,
    int y)
{
    canvas.draw_line(
        20, y, 460, y, kBlack);
}

void draw_double_rect(
    Canvas &canvas,
    const Rect &rect,
    GrayLevel color = kBlack)
{
    canvas.draw_rect(
        rect.x,
        rect.y,
        rect.width,
        rect.height,
        color);

    canvas.draw_rect(
        rect.x + 2,
        rect.y + 2,
        rect.width - 4,
        rect.height - 4,
        color);
}

void draw_back_arrow(Canvas &canvas)
{
    for (int offset = 0;
         offset < 3;
         ++offset) {

        canvas.draw_line(
            20, 33 + offset,
            35, 18 + offset,
            kBlack);

        canvas.draw_line(
            20, 33 + offset,
            35, 48 + offset,
            kBlack);
    }

    canvas.fill_rect(
        20, 33, 38, 3, kBlack);
}

void draw_header(
    Canvas &canvas,
    const char *title)
{
    draw_back_arrow(canvas);

    const Rect title_rect = {
        70, 8, 395, 60
    };

    draw_centered_in_rect(
        canvas,
        title_rect,
        title,
        3);

    draw_divider(canvas, 75);
}

void draw_button(
    Canvas &canvas,
    const Rect &rect,
    const char *label,
    bool selected,
    uint8_t scale = 2,
    bool enabled = true)
{
    GrayLevel foreground = kBlack;

    if (!enabled) {

        canvas.draw_rect(
            rect.x,
            rect.y,
            rect.width,
            rect.height,
            kLightGray);

        foreground = kGray;

    } else if (selected) {

        canvas.fill_rect(
            rect.x,
            rect.y,
            rect.width,
            rect.height,
            kBlack);

        foreground = kWhite;

    } else {

        draw_double_rect(
            canvas,
            rect);
    }

    draw_centered_in_rect(
        canvas,
        rect,
        label,
        scale,
        foreground);
}

void draw_skip(
    Canvas &canvas,
    const Rect &rect,
    bool selected)
{
    draw_centered_in_rect(
        canvas,
        rect,
        selected ? "SKIPPED" : "SKIP",
        2,
        kGray);
}

// ======================================================
// BOTTOM NAVIGATION
// ======================================================

void draw_navigation(
    Canvas &canvas,
    MoodTrackerPage page)
{
    canvas.draw_line(
        0, 744, 479, 744, kBlack);

    const bool today =
        page == MoodTrackerPage::Today;

    const bool history =
        page == MoodTrackerPage::History;

    const bool insights =
        page == MoodTrackerPage::Insights;

    draw_centered_in_rect(
        canvas,
        kTodayTab,
        "TODAY",
        2);

    draw_centered_in_rect(
        canvas,
        kHistoryTab,
        "HISTORY",
        2);

    draw_centered_in_rect(
        canvas,
        kInsightsTab,
        "INSIGHTS",
        2);

    if (today) {

        canvas.fill_rect(
            25, 790, 110, 4, kBlack);
    }

    if (history) {

        canvas.fill_rect(
            185, 790, 110, 4, kBlack);
    }

    if (insights) {

        canvas.fill_rect(
            345, 790, 110, 4, kBlack);
    }
}

// ======================================================
// DATE FORMATTING
// ======================================================

void format_date(
    uint32_t date_key,
    char *buffer,
    size_t buffer_size)
{
    static constexpr const char *kMonths[] = {

        "",
        "JANUARY",
        "FEBRUARY",
        "MARCH",
        "APRIL",
        "MAY",
        "JUNE",
        "JULY",
        "AUGUST",
        "SEPTEMBER",
        "OCTOBER",
        "NOVEMBER",
        "DECEMBER"
    };

    if (!mood_tracker_is_valid_date(date_key)) {

        std::snprintf(
            buffer,
            buffer_size,
            "DATE UNAVAILABLE");

        return;
    }

    const unsigned year =
        date_key / 10000U;

    const unsigned month =
        (date_key / 100U) % 100U;

    const unsigned day =
        date_key % 100U;

    std::snprintf(
        buffer,
        buffer_size,
        "%u %s %u",
        day,
        kMonths[month],
        year);
}

// ======================================================
// MOOD FACE DRAWING
// ======================================================

void draw_thick_line(
    Canvas &canvas,
    int x0,
    int y0,
    int x1,
    int y1,
    GrayLevel color)
{
    canvas.draw_line(
        x0, y0, x1, y1, color);

    canvas.draw_line(
        x0, y0 + 1,
        x1, y1 + 1,
        color);
}

void draw_sparkle(
    Canvas &canvas,
    int x,
    int y,
    int radius,
    GrayLevel color)
{
    canvas.draw_line(
        x - radius,
        y,
        x + radius,
        y,
        color);

    canvas.draw_line(
        x,
        y - radius,
        x,
        y + radius,
        color);
}

void draw_mood_face(
    Canvas &canvas,
    int cx,
    int cy,
    MoodLevel mood,
    GrayLevel color = kBlack)
{
    constexpr int radius = 30;

    canvas.draw_circle(
        cx, cy, radius, color);

    canvas.draw_circle(
        cx, cy, radius - 1, color);

    // Eyes

    canvas.fill_circle(
        cx - 10,
        cy - 8,
        3,
        color);

    canvas.fill_circle(
        cx + 10,
        cy - 8,
        3,
        color);

    // Facial expression

    switch (mood) {

    case MoodLevel::Amazing:

        draw_thick_line(
            canvas,
            cx - 14, cy + 3,
            cx - 9, cy + 14,
            color);

        draw_thick_line(
            canvas,
            cx - 9, cy + 14,
            cx + 9, cy + 14,
            color);

        draw_thick_line(
            canvas,
            cx + 9, cy + 14,
            cx + 14, cy + 3,
            color);

        draw_thick_line(
            canvas,
            cx - 14, cy + 3,
            cx + 14, cy + 3,
            color);

        draw_sparkle(
            canvas,
            cx - 26,
            cy - 29,
            4,
            color);

        draw_sparkle(
            canvas,
            cx + 26,
            cy - 29,
            4,
            color);

        break;

    case MoodLevel::Good:

        draw_thick_line(
            canvas,
            cx - 13, cy + 4,
            cx - 6, cy + 12,
            color);

        draw_thick_line(
            canvas,
            cx - 6, cy + 12,
            cx + 6, cy + 12,
            color);

        draw_thick_line(
            canvas,
            cx + 6, cy + 12,
            cx + 13, cy + 4,
            color);

        break;

    case MoodLevel::Okay:

        draw_thick_line(
            canvas,
            cx - 11, cy + 8,
            cx + 11, cy + 8,
            color);

        break;

    case MoodLevel::Low:

        draw_thick_line(
            canvas,
            cx - 11, cy + 13,
            cx - 5, cy + 6,
            color);

        draw_thick_line(
            canvas,
            cx - 5, cy + 6,
            cx + 5, cy + 6,
            color);

        draw_thick_line(
            canvas,
            cx + 5, cy + 6,
            cx + 11, cy + 13,
            color);

        break;

    case MoodLevel::Difficult:

        draw_thick_line(
            canvas,
            cx - 13, cy + 15,
            cx - 6, cy + 4,
            color);

        draw_thick_line(
            canvas,
            cx - 6, cy + 4,
            cx + 6, cy + 4,
            color);

        draw_thick_line(
            canvas,
            cx + 6, cy + 4,
            cx + 13, cy + 15,
            color);

        // A little tear

        canvas.draw_line(
            cx + 14, cy - 1,
            cx + 11, cy + 6,
            color);

        canvas.draw_line(
            cx + 14, cy - 1,
            cx + 17, cy + 6,
            color);

        canvas.draw_line(
            cx + 11, cy + 6,
            cx + 17, cy + 6,
            color);

        break;

    case MoodLevel::NotRecorded:
    default:

        canvas.draw_text(
            cx - 5,
            cy + 3,
            "?",
            2,
            color);

        break;
    }
}

void draw_mood_card(
    Canvas &canvas,
    const Rect &rect,
    MoodLevel mood,
    bool selected)
{
    if (selected) {

        draw_double_rect(
            canvas,
            rect,
            kBlack);
    }

    draw_mood_face(
        canvas,
        rect.x + rect.width / 2,
        rect.y + 43,
        mood,
        kBlack);

    const Rect label_rect = {
        rect.x + 2,
        rect.y + 80,
        rect.width - 4,
        28
    };

    draw_centered_in_rect(
        canvas,
        label_rect,
        mood_tracker_mood_label(mood),
        2);

    const int indicator_x =
        rect.x + rect.width / 2;

    const int indicator_y =
        rect.y + 113;

    if (selected) {

        canvas.fill_circle(
            indicator_x,
            indicator_y,
            5,
            kBlack);

    } else {

        canvas.draw_circle(
            indicator_x,
            indicator_y,
            5,
            kBlack);
    }
}

// ======================================================
// ACTIVITY SYMBOLS
// ======================================================

void draw_activity_symbol(
    Canvas &canvas,
    int x,
    int y,
    MoodActivity activity,
    GrayLevel color)
{
    switch (activity) {

    case MoodActivity::Work:

        canvas.draw_rect(
            x - 17, y - 10,
            34, 24, color);

        canvas.draw_rect(
            x - 7, y - 17,
            14, 8, color);

        canvas.draw_line(
            x - 17, y,
            x + 17, y,
            color);

        break;

    case MoodActivity::Exercise:

        canvas.fill_rect(
            x - 21, y - 4,
            42, 8, color);

        canvas.fill_rect(
            x - 21, y - 13,
            7, 26, color);

        canvas.fill_rect(
            x + 14, y - 13,
            7, 26, color);

        break;

    case MoodActivity::Nature:

        canvas.draw_line(
            x, y - 20,
            x - 19, y + 8,
            color);

        canvas.draw_line(
            x, y - 20,
            x + 19, y + 8,
            color);

        canvas.draw_line(
            x - 19, y + 8,
            x + 19, y + 8,
            color);

        canvas.fill_rect(
            x - 3, y + 8,
            6, 12, color);

        break;

    case MoodActivity::Meditation:

        canvas.draw_circle(
            x, y - 10,
            6, color);

        canvas.draw_line(
            x, y - 4,
            x, y + 10,
            color);

        canvas.draw_line(
            x, y + 1,
            x - 16, y + 10,
            color);

        canvas.draw_line(
            x, y + 1,
            x + 16, y + 10,
            color);

        canvas.draw_line(
            x - 16, y + 10,
            x + 16, y + 10,
            color);

        canvas.draw_line(
            x - 18, y + 16,
            x + 18, y + 16,
            color);

        break;

    case MoodActivity::Family:

        canvas.draw_line(
            x - 20, y,
            x, y - 19,
            color);

        canvas.draw_line(
            x, y - 19,
            x + 20, y,
            color);

        canvas.draw_rect(
            x - 15, y,
            30, 20, color);

        canvas.draw_rect(
            x - 4, y + 9,
            8, 11, color);

        break;

    case MoodActivity::Friends:

        canvas.draw_circle(
            x - 10, y - 9,
            6, color);

        canvas.draw_circle(
            x + 10, y - 9,
            6, color);

        canvas.draw_rect(
            x - 18, y,
            16, 16, color);

        canvas.draw_rect(
            x + 2, y,
            16, 16, color);

        break;

    case MoodActivity::Creativity:

        canvas.draw_circle(
            x, y, 17, color);

        canvas.fill_circle(
            x - 7, y - 6,
            3, color);

        canvas.fill_circle(
            x + 7, y - 6,
            3, color);

        canvas.fill_circle(
            x - 7, y + 7,
            3, color);

        canvas.fill_circle(
            x + 7, y + 7,
            3, color);

        break;

    case MoodActivity::Music:

        canvas.fill_circle(
            x - 8, y + 13,
            6, color);

        canvas.fill_rect(
            x - 3, y - 18,
            3, 32, color);

        canvas.draw_line(
            x, y - 18,
            x + 14, y - 12,
            color);

        canvas.draw_line(
            x + 14, y - 12,
            x + 14, y - 4,
            color);

        break;

    case MoodActivity::Relaxation:

        canvas.draw_rect(
            x - 16, y - 8,
            25, 21, color);

        canvas.draw_rect(
            x + 9, y - 5,
            9, 12, color);

        canvas.draw_line(
            x - 20, y + 18,
            x + 20, y + 18,
            color);

        break;

    case MoodActivity::Travel:

        canvas.draw_line(
            x, y - 20,
            x, y + 18,
            color);

        canvas.draw_line(
            x - 20, y + 3,
            x, y - 7,
            color);

        canvas.draw_line(
            x, y - 7,
            x + 20, y + 3,
            color);

        canvas.draw_line(
            x - 9, y + 18,
            x + 9, y + 18,
            color);

        break;

    case MoodActivity::SelfCare:

        canvas.draw_circle(
            x - 8, y - 5,
            9, color);

        canvas.draw_circle(
            x + 8, y - 5,
            9, color);

        canvas.draw_line(
            x - 16, y,
            x, y + 18,
            color);

        canvas.draw_line(
            x + 16, y,
            x, y + 18,
            color);

        break;

    case MoodActivity::Spirituality:

        draw_sparkle(
            canvas, x, y, 20, color);

        canvas.draw_line(
            x - 10, y - 10,
            x + 10, y + 10,
            color);

        canvas.draw_line(
            x - 10, y + 10,
            x + 10, y - 10,
            color);

        break;

    case MoodActivity::None:
    default:

        canvas.draw_circle(
            x, y, 12, color);

        break;
    }
}

void draw_activity_card(
    Canvas &canvas,
    const Rect &rect,
    MoodActivity activity,
    bool selected)
{
    const GrayLevel foreground =
        selected ? kWhite : kBlack;

    if (selected) {

        canvas.fill_rect(
            rect.x,
            rect.y,
            rect.width,
            rect.height,
            kBlack);

    } else {

        draw_double_rect(
            canvas,
            rect);
    }

    draw_activity_symbol(
        canvas,
        rect.x + rect.width / 2,
        rect.y + 34,
        activity,
        foreground);

    const Rect label_rect = {
        rect.x + 4,
        rect.y + 60,
        rect.width - 8,
        28
    };

    draw_centered_in_rect(
        canvas,
        label_rect,
        mood_tracker_activity_label(activity),
        2,
        foreground);

    if (selected) {

        const int x =
            rect.x + rect.width - 18;

        const int y =
            rect.y + 15;

        canvas.draw_line(
            x - 7, y,
            x - 2, y + 5,
            kWhite);

        canvas.draw_line(
            x - 2, y + 5,
            x + 6, y - 6,
            kWhite);
    }
}

unsigned count_selected_activities(
    uint16_t tags)
{
    unsigned count = 0U;

    while (tags != 0U) {

        count += tags & 1U;
        tags >>= 1U;
    }

    return count;
}

// ======================================================
// GENERIC TOUCH MAPPING
// ======================================================

MoodTrackerAction action_in_rects(
    const Rect *rects,
    const MoodTrackerAction *actions,
    size_t count,
    int x,
    int y)
{
    for (size_t index = 0U;
         index < count;
         ++index) {

        if (rects[index].contains(x, y)) {

            return actions[index];
        }
    }

    return MoodTrackerAction::None;
}

template <typename Value>
bool map_action(
    MoodTrackerAction action,
    const MoodTrackerAction *actions,
    const Value *values,
    size_t count,
    Value &output)
{
    for (size_t index = 0U;
         index < count;
         ++index) {

        if (actions[index] == action) {

            output = values[index];

            return true;
        }
    }

    return false;
}

MoodTrackerAction navigation_action(
    int x,
    int y)
{
    if (kTodayTab.contains(x, y)) {

        return MoodTrackerAction::OpenToday;
    }

    if (kHistoryTab.contains(x, y)) {

        return MoodTrackerAction::OpenHistory;
    }

    if (kInsightsTab.contains(x, y)) {

        return MoodTrackerAction::OpenInsights;
    }

    return MoodTrackerAction::None;
}


// ======================================================
// MT-05 - CALENDAR AND STATISTICS HELPERS
// ======================================================

constexpr const char *kCalendarMonths[] = {
    "",
    "JANUARY",
    "FEBRUARY",
    "MARCH",
    "APRIL",
    "MAY",
    "JUNE",
    "JULY",
    "AUGUST",
    "SEPTEMBER",
    "OCTOBER",
    "NOVEMBER",
    "DECEMBER"
};

constexpr const char *kWeekdayLabels[] = {
    "MON", "TUE", "WED", "THU",
    "FRI", "SAT", "SUN"
};

constexpr const char *kPeriodLabels[] = {
    "7D", "30D", "365D", "ALL"
};

constexpr int kCalendarX = 16;
constexpr int kCalendarY = 218;
constexpr int kCalendarCellWidth = 64;
constexpr int kCalendarCellHeight = 67;

// ======================================================
// CALCULATE WEEKDAY
// Monday = 0, Sunday = 6.
// ======================================================

int calendar_weekday(
    uint16_t year,
    uint8_t month,
    uint8_t day)
{
    const uint32_t date_key =
        static_cast<uint32_t>(year) * 10000U +
        static_cast<uint32_t>(month) * 100U +
        day;

    if (!mood_tracker_is_valid_date(date_key)) {
        return -1;
    }

    static constexpr int offsets[] = {
        0, 3, 2, 5, 0, 3,
        5, 1, 4, 6, 2, 4
    };

    int y = year;

    if (month < 3U) {
        --y;
    }

    const int sunday_based =
        (y +
         y / 4 -
         y / 100 +
         y / 400 +
         offsets[month - 1U] +
         day) % 7;

    return (sunday_based + 6) % 7;
}

// ======================================================
// SMALL MOOD FACE FOR CALENDAR
// ======================================================

void draw_small_mood_face(
    Canvas &canvas,
    int cx,
    int cy,
    MoodLevel mood,
    GrayLevel color = kBlack)
{
    constexpr int radius = 15;

    canvas.draw_circle(
        cx, cy, radius, color);

    canvas.fill_circle(
        cx - 5, cy - 4, 2, color);

    canvas.fill_circle(
        cx + 5, cy - 4, 2, color);

    switch (mood) {

    case MoodLevel::Amazing:

        canvas.draw_line(
            cx - 8, cy + 2,
            cx - 5, cy + 8, color);

        canvas.draw_line(
            cx - 5, cy + 8,
            cx + 5, cy + 8, color);

        canvas.draw_line(
            cx + 5, cy + 8,
            cx + 8, cy + 2, color);

        canvas.draw_line(
            cx - 8, cy + 2,
            cx + 8, cy + 2, color);

        break;

    case MoodLevel::Good:

        canvas.draw_line(
            cx - 7, cy + 2,
            cx - 3, cy + 6, color);

        canvas.draw_line(
            cx - 3, cy + 6,
            cx + 3, cy + 6, color);

        canvas.draw_line(
            cx + 3, cy + 6,
            cx + 7, cy + 2, color);

        break;

    case MoodLevel::Okay:

        canvas.draw_line(
            cx - 6, cy + 4,
            cx + 6, cy + 4, color);

        break;

    case MoodLevel::Low:

        canvas.draw_line(
            cx - 6, cy + 7,
            cx - 2, cy + 3, color);

        canvas.draw_line(
            cx - 2, cy + 3,
            cx + 2, cy + 3, color);

        canvas.draw_line(
            cx + 2, cy + 3,
            cx + 6, cy + 7, color);

        break;

    case MoodLevel::Difficult:

        canvas.draw_line(
            cx - 7, cy + 8,
            cx - 3, cy + 1, color);

        canvas.draw_line(
            cx - 3, cy + 1,
            cx + 3, cy + 1, color);

        canvas.draw_line(
            cx + 3, cy + 1,
            cx + 7, cy + 8, color);

        canvas.draw_line(
            cx + 9, cy,
            cx + 9, cy + 5, color);

        break;

    case MoodLevel::NotRecorded:
    default:

        canvas.draw_line(
            cx - 4, cy + 4,
            cx + 4, cy + 4, color);

        break;
    }
}

// ======================================================
// CALENDAR CELL
// ======================================================

void draw_calendar_cell(
    Canvas &canvas,
    const Rect &rect,
    uint8_t day,
    const MoodEntry *entry,
    bool is_today,
    bool is_future)
{
    const GrayLevel foreground =
        is_future ? kLightGray : kBlack;

    if (is_today) {

        draw_double_rect(
            canvas,
            rect,
            kBlack);

    } else {

        canvas.draw_rect(
            rect.x,
            rect.y,
            rect.width,
            rect.height,
            kLightGray);
    }

    char day_text[8] = {};

    std::snprintf(
        day_text,
        sizeof(day_text),
        "%u",
        static_cast<unsigned>(day));

    const Rect number_rect = {
        rect.x,
        rect.y + 3,
        rect.width,
        20
    };

    draw_centered_in_rect(
        canvas,
        number_rect,
        day_text,
        2,
        foreground);

    if (entry != nullptr) {

        draw_small_mood_face(
            canvas,
            rect.x + rect.width / 2,
            rect.y + 42,
            entry->mood,
            kBlack);

    } else {

        const int center_x =
            rect.x + rect.width / 2;

        canvas.draw_line(
            center_x - 4,
            rect.y + 43,
            center_x + 4,
            rect.y + 43,
            kLightGray);
    }
}

// ======================================================
// MONTHLY RECORDED DAYS
// ======================================================

unsigned calendar_month_recorded_days(
    const MoodTrackerHistory &history,
    uint16_t year,
    uint8_t month,
    uint32_t today)
{
    const uint32_t month_key =
        static_cast<uint32_t>(year) * 100U +
        month;

    unsigned count = 0U;

    for (size_t index = 0U;
         index < history.count;
         ++index) {

        const MoodEntry &entry =
            history.entries[index];

        if (entry.date_key / 100U ==
                month_key &&
            entry.date_key <= today &&
            mood_tracker_entry_is_valid(entry)) {

            ++count;
        }
    }

    return count;
}

// ======================================================
// DAY COUNT BETWEEN TWO DATES
// Inclusive of both dates.
// ======================================================

uint32_t count_calendar_days(
    uint32_t first,
    uint32_t last)
{
    if (!mood_tracker_is_valid_date(first) ||
        !mood_tracker_is_valid_date(last) ||
        first > last) {

        return 0U;
    }

    uint32_t count = 1U;

    while (first < last) {

        first = mood_tracker_next_day(first);

        if (first == 0U) {
            break;
        }

        ++count;
    }

    return count;
}

// ======================================================
// DAYS AVAILABLE IN SELECTED MONTH
// Future dates are excluded.
// ======================================================

unsigned calendar_available_days(
    uint16_t year,
    uint8_t month,
    uint32_t today)
{
    const uint32_t month_key =
        static_cast<uint32_t>(year) * 100U +
        month;

    const uint32_t current_month =
        today / 100U;

    if (month_key > current_month) {

        return 0U;
    }

    if (month_key == current_month) {

        return today % 100U;
    }

    return mood_tracker_days_in_month(
        year,
        month);
}

// ======================================================
// PERIOD START FOR GRAPH
// All-time begins at first available entry.
// ======================================================

uint32_t graph_start_date(
    const MoodTrackerHistory &history,
    uint32_t today,
    MoodTrackerPeriod period)
{
    if (period != MoodTrackerPeriod::AllTime) {

        return mood_tracker_period_start(
            today,
            period);
    }

    for (size_t index = 0U;
         index < history.count;
         ++index) {

        const MoodEntry &entry =
            history.entries[index];

        if (mood_tracker_entry_is_valid(entry) &&
            entry.date_key <= today) {

            return entry.date_key;
        }
    }

    return today;
}

// ======================================================
// DRAW MOOD TREND
//
// Unrecorded days are not represented as zero.
// The line is interrupted when a day is missing.
// ======================================================

void draw_mood_trend(
    Canvas &canvas,
    const MoodTrackerState &state,
    const MoodTrackerHistory &history)
{
    constexpr int left = 43;
    constexpr int right = 455;
    constexpr int top = 260;
    constexpr int bottom = 413;

    const uint32_t today =
        state.today.date_key;

    const uint32_t start =
        graph_start_date(
            history,
            today,
            state.period);

    const uint32_t day_count =
        count_calendar_days(
            start,
            today);

    // Graph grid and mood scale.

    for (int level = 1;
         level <= 5;
         ++level) {

        const int y =
            bottom -
            (level - 1) *
                (bottom - top) / 4;

        char label[4] = {};

        std::snprintf(
            label,
            sizeof(label),
            "%d",
            level);

        canvas.draw_text(
            20,
            y - 6,
            label,
            2,
            kGray);

        canvas.draw_line(
            left,
            y,
            right,
            y,
            kLightGray);
    }

    bool has_previous = false;
    bool has_data = false;

    int previous_x = 0;
    int previous_y = 0;

    uint32_t previous_date = 0U;
    uint32_t graph_date = start;

    uint32_t day_offset = 0U;

    for (size_t index = 0U;
         index < history.count;
         ++index) {

        const MoodEntry &entry =
            history.entries[index];

        if (!mood_tracker_entry_is_valid(entry) ||
            entry.date_key < start ||
            entry.date_key > today ||
            day_count == 0U) {

            continue;
        }

        // Advance the date axis only once across
        // the complete period, not once per record.

        while (graph_date < entry.date_key) {

            graph_date =
                mood_tracker_next_day(graph_date);

            if (graph_date == 0U) {
                break;
            }

            ++day_offset;
        }

        const int x =
            day_count <= 1U
                ? (left + right) / 2
                : left +
                    static_cast<int>(
                        static_cast<uint64_t>(
                            day_offset) *
                        (right - left) /
                        (day_count - 1U));

        const int y =
            bottom -
            (static_cast<int>(entry.mood) - 1) *
                (bottom - top) / 4;

        // Only connect consecutive calendar days.

        if (has_previous &&
            mood_tracker_next_day(previous_date) ==
                entry.date_key) {

            canvas.draw_line(
                previous_x,
                previous_y,
                x,
                y,
                kBlack);

            canvas.draw_line(
                previous_x,
                previous_y + 1,
                x,
                y + 1,
                kBlack);
        }

        canvas.fill_circle(
            x,
            y,
            day_count <= 30U ? 4 : 2,
            kBlack);

        previous_x = x;
        previous_y = y;
        previous_date = entry.date_key;

        has_previous = true;
        has_data = true;
    }

    if (!has_data) {

        const Rect empty_rect = {
            left + 10,
            top + 36,
            right - left - 20,
            70
        };

        canvas.fill_rect(
            empty_rect.x,
            empty_rect.y,
            empty_rect.width,
            empty_rect.height,
            kWhite);

        draw_centered_in_rect(
            canvas,
            empty_rect,
            "NO MOOD DATA YET",
            2,
            kGray);
    }

    // Graph date labels.

    if (day_count != 0U) {

        char start_text[16] = {};
        char end_text[16] = {};

        std::snprintf(
            start_text,
            sizeof(start_text),
            "%02u/%02u",
            static_cast<unsigned>(
                start % 100U),
            static_cast<unsigned>(
                (start / 100U) % 100U));

        std::snprintf(
            end_text,
            sizeof(end_text),
            "%02u/%02u",
            static_cast<unsigned>(
                today % 100U),
            static_cast<unsigned>(
                (today / 100U) % 100U));

        canvas.draw_text(
            left,
            426,
            start_text,
            2,
            kGray);

        canvas.draw_text(
            right - text_width(end_text, 2),
            426,
            end_text,
            2,
            kGray);
    }
}

// ======================================================
// MOOD DISTRIBUTION BAR
// ======================================================

void draw_distribution_row(
    Canvas &canvas,
    int y,
    MoodLevel mood,
    uint32_t count,
    uint32_t total)
{
    constexpr int bar_x = 146;
    constexpr int bar_width = 245;
    constexpr int bar_height = 14;

    canvas.draw_text(
        20,
        y,
        mood_tracker_mood_label(mood),
        2,
        kBlack);

    const int filled_width =
        total == 0U
            ? 0
            : static_cast<int>(
                static_cast<uint64_t>(count) *
                bar_width / total);

    canvas.draw_rect(
        bar_x,
        y,
        bar_width,
        bar_height,
        kGray);

    if (filled_width > 2) {

        canvas.fill_rect(
            bar_x + 1,
            y + 1,
            filled_width - 2,
            bar_height - 2,
            kBlack);
    }

    const unsigned percent =
        total == 0U
            ? 0U
            : static_cast<unsigned>(
                (static_cast<uint64_t>(count) *
                 100U + total / 2U) /
                total);

    char percentage[8] = {};

    if (total == 0U) {

        std::snprintf(
            percentage,
            sizeof(percentage),
            "--");

    } else {

        std::snprintf(
            percentage,
            sizeof(percentage),
            "%u%%",
            percent);
    }

    canvas.draw_text(
        460 - text_width(percentage, 2),
        y,
        percentage,
        2,
        kBlack);
}

// ======================================================
// STATISTICS VALUE BOX
// ======================================================

void draw_statistic_value(
    Canvas &canvas,
    const Rect &rect,
    const char *label,
    const char *value,
    uint8_t value_scale = 4)
{
    const Rect label_rect = {
        rect.x,
        rect.y,
        rect.width,
        25
    };

    const Rect value_rect = {
        rect.x,
        rect.y + 28,
        rect.width,
        rect.height - 28
    };

    draw_centered_in_rect(
        canvas,
        label_rect,
        label,
        2,
        kGray);

    draw_centered_in_rect(
        canvas,
        value_rect,
        value,
        value_scale,
        kBlack);
}

// ======================================================
// OPTIONAL WELLBEING AVERAGE
// ======================================================

void draw_wellbeing_average(
    Canvas &canvas,
    const Rect &rect,
    const char *label,
    float average)
{
    char value[16] = {};

    if (average > 0.0F) {

        std::snprintf(
            value,
            sizeof(value),
            "%.1f/3",
            static_cast<double>(average));

    } else {

        std::snprintf(
            value,
            sizeof(value),
            "--");
    }

    draw_statistic_value(
        canvas,
        rect,
        label,
        value,
        2);
}

}  // namespace

// ======================================================
// TODAY PAGE
// ======================================================

void mood_tracker_page_render_today(
    Canvas &canvas,
    const MoodTrackerState &state)
{
    begin_page(canvas);

    draw_header(
        canvas,
        "MOOD TRACKER");

    char date_text[40] = {};

    format_date(
        state.today.date_key,
        date_text,
        sizeof(date_text));

    draw_centered(
        canvas,
        95,
        date_text,
        2,
        kGray);

    draw_centered(
        canvas,
        125,
        "HOW ARE YOU FEELING?",
        3);

    draw_centered(
        canvas,
        157,
        "MELEM BULU MELEM?",
        2);

    // Five daily mood choices

    for (size_t index = 0U;
         index < 5U;
         ++index) {

        draw_mood_card(
            canvas,
            kMoodRects[index],
            kMoodValues[index],
            state.today.mood ==
                kMoodValues[index]);
    }

    draw_divider(canvas, 327);

    draw_centered(
        canvas,
        350,
        "HOW IS YOUR ENERGY?",
        3);

    // Optional physical energy

    for (size_t index = 0U;
         index < 3U;
         ++index) {

        draw_button(
            canvas,
            kEnergyRects[index],
            mood_tracker_energy_label(
                kEnergyValues[index]),
            state.today.energy ==
                kEnergyValues[index],
            2);
    }

    draw_skip(
        canvas,
        kEnergyClearRect,
        state.today.energy ==
            EnergyLevel::NotRecorded);

    // Additional holistic questions

    draw_button(
        canvas,
        kHolisticRect,
        "YOUR INNER WORLD >",
        false,
        3);

    // Daily activities

    char activity_text[40] = {};

    const unsigned activity_count =
        count_selected_activities(
            state.today.activity_tags);

    if (activity_count == 0U) {

        std::snprintf(
            activity_text,
            sizeof(activity_text),
            "DAILY ACTIVITIES >");

    } else {

        std::snprintf(
            activity_text,
            sizeof(activity_text),
            "DAILY ACTIVITIES (%u) >",
            activity_count);
    }

    draw_button(
        canvas,
        kActivitiesRect,
        activity_text,
        false,
        2);

    // Save state

    const bool can_save =
        mood_tracker_state_can_save(state);

    const bool saved =
        state.saved_today &&
        !state.has_unsaved_changes;

    const char *save_label =
        saved ? "CHECK-IN SAVED"
              : "SAVE MY DAY";

    draw_button(
        canvas,
        kSaveRect,
        save_label,
        can_save,
        3,
        can_save || saved);

    // Status message or Florzinha response

    const char *message = nullptr;

    if (state.storage_error) {

        message = "UNABLE TO SAVE. CHECK STORAGE.";

    } else if (
        !mood_tracker_is_valid_date(
            state.today.date_key)) {

        message = "DATE UNAVAILABLE.";

    } else if (saved) {

        message =
            mood_tracker_response(
                state.today.mood,
                state.today.date_key);

    } else if (
        state.today.mood ==
        MoodLevel::NotRecorded) {

        message = "CHOOSE HOW YOU FEEL, BUFU.";

    } else {

        message = "EVERY FEELING IS WELCOME.";
    }

    const Rect message_rect = {
        10, 709, 460, 32
    };

    draw_centered_in_rect(
        canvas,
        message_rect,
        message,
        2,
        kGray);

    draw_navigation(
        canvas,
        MoodTrackerPage::Today);
}

// ======================================================
// YOUR INNER WORLD
// ======================================================

void mood_tracker_page_render_holistic(
    Canvas &canvas,
    const MoodTrackerState &state)
{
    begin_page(canvas);

    draw_header(
        canvas,
        "YOUR INNER WORLD");

    draw_centered(
        canvas,
        102,
        "A LITTLE MELEM MOMENT",
        2,
        kGray);

    // Mental clarity

    draw_centered(
        canvas,
        148,
        "MENTAL CLARITY",
        3);

    for (size_t index = 0U;
         index < 3U;
         ++index) {

        draw_button(
            canvas,
            kClarityRects[index],
            mood_tracker_clarity_label(
                kClarityValues[index]),
            state.today.mental_clarity ==
                kClarityValues[index],
            2);
    }

    draw_skip(
        canvas,
        kClaritySkipRect,
        state.today.mental_clarity ==
            MentalClarity::NotRecorded);

    // Inner peace

    draw_centered(
        canvas,
        298,
        "INNER PEACE",
        3);

    for (size_t index = 0U;
         index < 3U;
         ++index) {

        draw_button(
            canvas,
            kPeaceRects[index],
            mood_tracker_peace_label(
                kPeaceValues[index]),
            state.today.inner_peace ==
                kPeaceValues[index],
            2);
    }

    draw_skip(
        canvas,
        kPeaceSkipRect,
        state.today.inner_peace ==
            InnerPeace::NotRecorded);

    // Sleep quality

    draw_centered(
        canvas,
        448,
        "SLEEP QUALITY",
        3);

    for (size_t index = 0U;
         index < 3U;
         ++index) {

        draw_button(
            canvas,
            kSleepRects[index],
            mood_tracker_sleep_label(
                kSleepValues[index]),
            state.today.sleep_quality ==
                kSleepValues[index],
            2);
    }

    draw_skip(
        canvas,
        kSleepSkipRect,
        state.today.sleep_quality ==
            SleepQuality::NotRecorded);

    draw_centered(
        canvas,
        598,
        "EVERY QUESTION IS OPTIONAL",
        2,
        kGray);

    draw_button(
        canvas,
        kHolisticActivitiesRect,
        "DAILY ACTIVITIES >",
        false,
        3);

    draw_button(
        canvas,
        kHolisticDoneRect,
        "BACK TO TODAY",
        true,
        3);

    draw_centered(
        canvas,
        770,
        "BE GENTLE WITH YOURSELF.",
        2,
        kGray);
}

// ======================================================
// DAILY ACTIVITIES PAGE
// ======================================================

void mood_tracker_page_render_activities(
    Canvas &canvas,
    const MoodTrackerState &state)
{
    begin_page(canvas);

    draw_header(
        canvas,
        "DAILY ACTIVITIES");

    draw_centered(
        canvas,
        100,
        "WHAT DID YOU DO TODAY?",
        3);

    draw_centered(
        canvas,
        133,
        "SELECT EVERYTHING THAT APPLIES",
        2,
        kGray);

    for (size_t index = 0U;
         index < 12U;
         ++index) {

        draw_activity_card(
            canvas,
            kActivityRects[index],
            kActivityValues[index],
            mood_tracker_state_has_activity(
                state,
                kActivityValues[index]));
    }

    char count_text[40] = {};

    std::snprintf(
        count_text,
        sizeof(count_text),
        "%u ACTIVITIES SELECTED",
        count_selected_activities(
            state.today.activity_tags));

    draw_centered(
        canvas,
        637,
        count_text,
        2);

    draw_centered(
        canvas,
        663,
        "LITTLE MOMENTS MATTER.",
        2,
        kGray);

    draw_button(
        canvas,
        kActivitiesDoneRect,
        "BACK TO TODAY",
        true,
        3);

    draw_centered(
        canvas,
        770,
        "UAGU! MAKE TODAY YOUR OWN.",
        2,
        kGray);
}

// ======================================================
// HISTORY PAGE
// Temporary interface for MT-04.
// Full calendar will be implemented in MT-05.
// ======================================================


void mood_tracker_page_render_history(
    Canvas &canvas,
    const MoodTrackerState &state,
    const MoodTrackerHistory &history)
{
    begin_page(canvas);

    draw_header(
        canvas,
        "MOOD HISTORY");

    const uint16_t year =
        state.selected_year;

    const uint8_t month =
        state.selected_month;

    const uint8_t days =
        mood_tracker_days_in_month(
            year,
            month);

    const uint32_t today =
        state.today.date_key;

    if (days == 0U ||
        !mood_tracker_is_valid_date(today)) {

        draw_centered(
            canvas,
            330,
            "DATE UNAVAILABLE",
            3);

        draw_centered(
            canvas,
            380,
            "CHECK THE DEVICE CLOCK.",
            2,
            kGray);

        draw_navigation(
            canvas,
            MoodTrackerPage::History);

        return;
    }

    // ==================================================
    // MONTH NAVIGATION
    // ==================================================

    char month_title[40] = {};

    std::snprintf(
        month_title,
        sizeof(month_title),
        "%s %u",
        kCalendarMonths[month],
        static_cast<unsigned>(year));

    const Rect month_title_rect = {
        85, 100, 310, 65
    };

    draw_centered_in_rect(
        canvas,
        month_title_rect,
        month_title,
        3);

    const uint32_t selected_month_key =
        static_cast<uint32_t>(year) * 100U +
        month;

    const bool can_go_previous =
        selected_month_key > 197001U;

    const bool can_go_next =
        selected_month_key < today / 100U;

    draw_button(
        canvas,
        kPreviousMonthRect,
        "<",
        false,
        3,
        can_go_previous);

    draw_button(
        canvas,
        kNextMonthRect,
        ">",
        false,
        3,
        can_go_next);

    // ==================================================
    // WEEKDAY HEADERS
    // ==================================================

    for (int column = 0;
         column < 7;
         ++column) {

        const Rect weekday_rect = {

            kCalendarX +
                column * kCalendarCellWidth,

            180,

            kCalendarCellWidth,

            30
        };

        draw_centered_in_rect(
            canvas,
            weekday_rect,
            kWeekdayLabels[column],
            2,
            kGray);
    }

    // ==================================================
    // DRAW MONTH GRID
    // ==================================================

    const int first_weekday =
        calendar_weekday(
            year,
            month,
            1U);

    for (uint8_t day = 1U;
         day <= days;
         ++day) {

        const int position =
            first_weekday + day - 1;

        const int column =
            position % 7;

        const int row =
            position / 7;

        const Rect cell = {

            kCalendarX +
                column * kCalendarCellWidth,

            kCalendarY +
                row * kCalendarCellHeight,

            kCalendarCellWidth - 3,

            kCalendarCellHeight - 3
        };

        const uint32_t date_key =
            static_cast<uint32_t>(year) *
                10000U +
            static_cast<uint32_t>(month) *
                100U +
            day;

        const bool is_today =
            date_key == today;

        const bool is_future =
            date_key > today;

        const MoodEntry *entry =
            is_future
                ? nullptr
                : mood_tracker_storage_find(
                    history,
                    date_key);

        draw_calendar_cell(
            canvas,
            cell,
            day,
            entry,
            is_today,
            is_future);
    }

    // ==================================================
    // MONTHLY TRACKING SUMMARY
    // ==================================================

    draw_divider(
        canvas,
        631);

    const unsigned recorded =
        calendar_month_recorded_days(
            history,
            year,
            month,
            today);

    const unsigned available =
        calendar_available_days(
            year,
            month,
            today);

    char summary[40] = {};

    std::snprintf(
        summary,
        sizeof(summary),
        "%u / %u DAYS RECORDED",
        recorded,
        available);

    draw_centered(
        canvas,
        650,
        summary,
        2);

    const unsigned completion =
        available == 0U
            ? 0U
            : recorded * 100U / available;

    char completion_text[40] = {};

    std::snprintf(
        completion_text,
        sizeof(completion_text),
        "%u%% CHECK-IN COMPLETION",
        completion);

    draw_centered(
        canvas,
        677,
        completion_text,
        2,
        kGray);

    draw_centered(
        canvas,
        710,
        "EVERY DAY TELLS A STORY, BUFU.",
        2,
        kBlack);

    // ==================================================
    // BOTTOM NAVIGATION
    // ==================================================

    draw_navigation(
        canvas,
        MoodTrackerPage::History);
}

// ======================================================
// INSIGHTS PAGE
// Temporary interface for MT-04.
// Full charts will be implemented in MT-05.
// ======================================================


void mood_tracker_page_render_insights(
    Canvas &canvas,
    const MoodTrackerState &state,
    const MoodTrackerHistory &history)
{
    begin_page(canvas);

    draw_header(
        canvas,
        "YOUR INSIGHTS");

    const MoodStatistics statistics =
        mood_tracker_storage_statistics(
            history,
            state.today.date_key,
            state.period);

    // ==================================================
    // PERIOD SELECTOR
    // ==================================================

    for (size_t index = 0U;
         index < 4U;
         ++index) {

        draw_button(
            canvas,
            kPeriodRects[index],
            kPeriodLabels[index],
            state.period ==
                kPeriodValues[index],
            2);
    }

    // ==================================================
    // MAIN STATISTICS
    // ==================================================

    char mood_average[24] = {};
    char recorded_days[24] = {};

    if (statistics.recorded_days > 0U) {

        std::snprintf(
            mood_average,
            sizeof(mood_average),
            "%.1f/5",
            static_cast<double>(
                statistics.average_mood));

    } else {

        std::snprintf(
            mood_average,
            sizeof(mood_average),
            "--/5");
    }

    std::snprintf(
        recorded_days,
        sizeof(recorded_days),
        "%u",
        static_cast<unsigned>(
            statistics.recorded_days));

    const Rect mood_average_rect = {
        20, 169, 210, 77
    };

    const Rect recorded_days_rect = {
        250, 169, 210, 77
    };

    draw_statistic_value(
        canvas,
        mood_average_rect,
        "AVERAGE MOOD",
        mood_average,
        4);

    draw_statistic_value(
        canvas,
        recorded_days_rect,
        "DAYS TRACKED",
        recorded_days,
        4);

    // ==================================================
    // MOOD TREND CHART
    // ==================================================

    draw_mood_trend(
        canvas,
        state,
        history);

    // ==================================================
    // MOOD DISTRIBUTION
    // ==================================================

    draw_divider(
        canvas,
        450);

    draw_centered(
        canvas,
        461,
        "MOOD DISTRIBUTION",
        2);

    for (int index = 0;
         index < 5;
         ++index) {

        const int mood_value =
            5 - index;

        draw_distribution_row(
            canvas,
            489 + index * 23,
            static_cast<MoodLevel>(
                mood_value),
            statistics.mood_distribution[
                mood_value],
            statistics.recorded_days);
    }

    // ==================================================
    // HOLISTIC WELLBEING AVERAGES
    // ==================================================

    draw_divider(
        canvas,
        605);

    const Rect energy_rect = {
        10, 610, 115, 49
    };

    const Rect clarity_rect = {
        125, 610, 115, 49
    };

    const Rect peace_rect = {
        240, 610, 115, 49
    };

    const Rect sleep_rect = {
        355, 610, 115, 49
    };

    draw_wellbeing_average(
        canvas,
        energy_rect,
        "ENERGY",
        statistics.average_energy);

    draw_wellbeing_average(
        canvas,
        clarity_rect,
        "CLARITY",
        statistics.average_mental_clarity);

    draw_wellbeing_average(
        canvas,
        peace_rect,
        "PEACE",
        statistics.average_inner_peace);

    draw_wellbeing_average(
        canvas,
        sleep_rect,
        "SLEEP",
        statistics.average_sleep_quality);

    // ==================================================
    // TRACKING STREAKS
    // ==================================================

    char current_streak[24] = {};
    char longest_streak[24] = {};

    std::snprintf(
        current_streak,
        sizeof(current_streak),
        "%u DAYS",
        static_cast<unsigned>(
            statistics.current_streak));

    std::snprintf(
        longest_streak,
        sizeof(longest_streak),
        "%u DAYS",
        static_cast<unsigned>(
            statistics.longest_streak));

    const Rect current_streak_rect = {
        20, 661, 210, 52
    };

    const Rect longest_streak_rect = {
        250, 661, 210, 52
    };

    draw_statistic_value(
        canvas,
        current_streak_rect,
        "CURRENT STREAK",
        current_streak,
        2);

    draw_statistic_value(
        canvas,
        longest_streak_rect,
        "BEST STREAK",
        longest_streak,
        2);

    // ==================================================
    // FLORZINHA MESSAGE
    // ==================================================

    draw_centered(
        canvas,
        721,
        "ONE LITTLE BULU AT A TIME.",
        2,
        kGray);

    draw_navigation(
        canvas,
        MoodTrackerPage::Insights);
}

// ======================================================
// MAIN PAGE DISPATCHER
// ======================================================

void mood_tracker_page_render(
    Canvas &canvas,
    const MoodTrackerState &state,
    const MoodTrackerHistory &history)
{
    switch (state.page) {

    case MoodTrackerPage::Today:

        mood_tracker_page_render_today(
            canvas,
            state);

        break;

    case MoodTrackerPage::HolisticCheckIn:

        mood_tracker_page_render_holistic(
            canvas,
            state);

        break;

    case MoodTrackerPage::Activities:

        mood_tracker_page_render_activities(
            canvas,
            state);

        break;

    case MoodTrackerPage::History:

        mood_tracker_page_render_history(
            canvas,
            state,
            history);

        break;

    case MoodTrackerPage::Insights:

        mood_tracker_page_render_insights(
            canvas,
            state,
            history);

        break;
    }
}

// ======================================================
// TOUCH INPUT DISPATCHER
// ======================================================

MoodTrackerAction mood_tracker_page_action_at(
    MoodTrackerPage page,
    int x,
    int y)
{
    if (x < 0 ||
        y < 0 ||
        x >= kScreenWidth ||
        y >= kScreenHeight) {

        return MoodTrackerAction::None;
    }

    if (kBackRect.contains(x, y)) {

        return MoodTrackerAction::Back;
    }

    MoodTrackerAction action =
        MoodTrackerAction::None;

    switch (page) {

    // --------------------------------------------------
    // TODAY
    // --------------------------------------------------

    case MoodTrackerPage::Today:

        action = action_in_rects(
            kMoodRects,
            kMoodActions,
            5U,
            x, y);

        if (action != MoodTrackerAction::None) {
            return action;
        }

        action = action_in_rects(
            kEnergyRects,
            kEnergyActions,
            3U,
            x, y);

        if (action != MoodTrackerAction::None) {
            return action;
        }

        if (kEnergyClearRect.contains(x, y)) {

            return MoodTrackerAction::EnergyClear;
        }

        if (kHolisticRect.contains(x, y)) {

            return MoodTrackerAction::OpenHolistic;
        }

        if (kActivitiesRect.contains(x, y)) {

            return MoodTrackerAction::OpenActivities;
        }

        if (kSaveRect.contains(x, y)) {

            return MoodTrackerAction::Save;
        }

        return navigation_action(x, y);

    // --------------------------------------------------
    // HOLISTIC CHECK-IN
    // --------------------------------------------------

    case MoodTrackerPage::HolisticCheckIn:

        action = action_in_rects(
            kClarityRects,
            kClarityActions,
            3U,
            x, y);

        if (action != MoodTrackerAction::None) {
            return action;
        }

        action = action_in_rects(
            kPeaceRects,
            kPeaceActions,
            3U,
            x, y);

        if (action != MoodTrackerAction::None) {
            return action;
        }

        action = action_in_rects(
            kSleepRects,
            kSleepActions,
            3U,
            x, y);

        if (action != MoodTrackerAction::None) {
            return action;
        }

        if (kClaritySkipRect.contains(x, y)) {

            return MoodTrackerAction::ClaritySkip;
        }

        if (kPeaceSkipRect.contains(x, y)) {

            return MoodTrackerAction::PeaceSkip;
        }

        if (kSleepSkipRect.contains(x, y)) {

            return MoodTrackerAction::SleepSkip;
        }

        if (kHolisticActivitiesRect.contains(x, y)) {

            return MoodTrackerAction::OpenActivities;
        }

        if (kHolisticDoneRect.contains(x, y)) {

            return MoodTrackerAction::OpenToday;
        }

        break;

    // --------------------------------------------------
    // ACTIVITIES
    // --------------------------------------------------

    case MoodTrackerPage::Activities:

        action = action_in_rects(
            kActivityRects,
            kActivityActions,
            12U,
            x, y);

        if (action != MoodTrackerAction::None) {
            return action;
        }

        if (kActivitiesDoneRect.contains(x, y)) {

            return MoodTrackerAction::OpenToday;
        }

        break;

    // --------------------------------------------------
    // HISTORY
    // --------------------------------------------------

    
// --------------------------------------------------
// HISTORY
// --------------------------------------------------

case MoodTrackerPage::History:

    if (kPreviousMonthRect.contains(x, y)) {

        return MoodTrackerAction::PreviousMonth;
    }

    if (kNextMonthRect.contains(x, y)) {

        return MoodTrackerAction::NextMonth;
    }

    return navigation_action(x, y);

// --------------------------------------------------
// INSIGHTS
// --------------------------------------------------

case MoodTrackerPage::Insights:

    action = action_in_rects(
        kPeriodRects,
        kPeriodActions,
        4U,
        x,
        y);

    if (action != MoodTrackerAction::None) {

        return action;
    }

    return navigation_action(x, y);

    }

    return MoodTrackerAction::None;
}

// ======================================================
// MAP TOUCH ACTION TO MOOD
// ======================================================

bool mood_tracker_action_mood(
    MoodTrackerAction action,
    MoodLevel &mood)
{
    return map_action(
        action,
        kMoodActions,
        kMoodValues,
        5U,
        mood);
}

// ======================================================
// MAP TOUCH ACTION TO ENERGY
// ======================================================

bool mood_tracker_action_energy(
    MoodTrackerAction action,
    EnergyLevel &energy)
{
    if (action == MoodTrackerAction::EnergyClear) {

        energy = EnergyLevel::NotRecorded;

        return true;
    }

    return map_action(
        action,
        kEnergyActions,
        kEnergyValues,
        3U,
        energy);
}

// ======================================================
// MAP TOUCH ACTION TO MENTAL CLARITY
// ======================================================

bool mood_tracker_action_clarity(
    MoodTrackerAction action,
    MentalClarity &clarity)
{
    if (action == MoodTrackerAction::ClaritySkip) {

        clarity = MentalClarity::NotRecorded;

        return true;
    }

    return map_action(
        action,
        kClarityActions,
        kClarityValues,
        3U,
        clarity);
}

// ======================================================
// MAP TOUCH ACTION TO INNER PEACE
// ======================================================

bool mood_tracker_action_peace(
    MoodTrackerAction action,
    InnerPeace &peace)
{
    if (action == MoodTrackerAction::PeaceSkip) {

        peace = InnerPeace::NotRecorded;

        return true;
    }

    return map_action(
        action,
        kPeaceActions,
        kPeaceValues,
        3U,
        peace);
}

// ======================================================
// MAP TOUCH ACTION TO SLEEP QUALITY
// ======================================================

bool mood_tracker_action_sleep(
    MoodTrackerAction action,
    SleepQuality &quality)
{
    if (action == MoodTrackerAction::SleepSkip) {

        quality = SleepQuality::NotRecorded;

        return true;
    }

    return map_action(
        action,
        kSleepActions,
        kSleepValues,
        3U,
        quality);
}

// ======================================================
// MAP TOUCH ACTION TO ACTIVITY
// ======================================================

bool mood_tracker_action_activity(
    MoodTrackerAction action,
    MoodActivity &activity)
{
    return map_action(
        action,
        kActivityActions,
        kActivityValues,
        12U,
        activity);
}

// ======================================================
// MAP TOUCH ACTION TO STATISTICS PERIOD
// ======================================================

bool mood_tracker_action_period(
    MoodTrackerAction action,
    MoodTrackerPeriod &period)
{
    return map_action(
        action,
        kPeriodActions,
        kPeriodValues,
        4U,
        period);
}
