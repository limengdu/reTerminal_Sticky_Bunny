
#include "app_pages.h"

#include <array>
#include <cstring>

#include "app_launcher_assets.h"
#include "canvas.h"
#include "font.h"
#include "pixel_asset.h"

#ifndef STICKY_ONBOARDING_TEST_MODE
#define STICKY_ONBOARDING_TEST_MODE 0
#endif

namespace {

// ======================================================
// LAUNCHER CONFIGURATION
// ======================================================

struct LauncherCard {

    StickyAppId app;

    int x;
    int y;

    int width;
    int height;

    int asset_y;
    int label_y;
};

struct LauncherLabel {

    const char *first_line;
    const char *second_line;
};

struct TextInkBounds {

    int left;
    int top;

    int width;
    int height;
};

constexpr size_t kCardCount = 4U;

constexpr int kPortraitContentOffsetY = 40;

constexpr int kLandscapeContentOffsetY = 30;

// ======================================================
// TEXT HELPERS
// ======================================================

int text_width(
    const char *text,
    int scale)
{
    const size_t length =
        std::strlen(text);

    return length == 0U

        ? 0

        : (static_cast<int>(length) *
            6 - 1) * scale;
}

TextInkBounds text_ink_bounds(
    const char *text,
    int scale)
{
    int first_column = -1;
    int last_column = -1;

    int first_row = -1;
    int last_row = -1;

    int cursor_column = 0;

    for (const char *character = text;
         *character != '\0';
         ++character) {

        const FontGlyph &glyph =
            font_get_glyph(*character);

        for (int column = 0;
             column < kFontWidth;
             ++column) {

            for (int row = 0;
                 row < kFontHeight;
                 ++row) {

                if ((glyph.columns[column] &
                    (1U << row)) == 0U) {

                    continue;
                }

                const int visible_column =
                    cursor_column + column;

                if (first_column < 0 ||
                    visible_column <
                        first_column) {

                    first_column =
                        visible_column;
                }

                if (visible_column >
                    last_column) {

                    last_column =
                        visible_column;
                }

                if (first_row < 0 ||
                    row < first_row) {

                    first_row = row;
                }

                if (row > last_row) {

                    last_row = row;
                }
            }
        }

        cursor_column +=
            kFontWidth + kFontSpacing;
    }

    if (first_column < 0 ||
        first_row < 0) {

        return {0, 0, 0, 0};
    }

    return {

        first_column * scale,

        first_row * scale,

        (last_column -
            first_column + 1) * scale,

        (last_row -
            first_row + 1) * scale
    };
}

void draw_centered_text(
    Canvas &canvas,
    int center_x,
    int y,
    const char *text,
    int scale,
    GrayLevel color = GrayLevel::Black)
{
    canvas.draw_text(

        center_x -
            text_width(text, scale) / 2,

        y,

        text,

        scale,

        color);
}

// ======================================================
// ORIGINAL FOUR APPLICATION CARDS
// ======================================================

std::array<LauncherCard, kCardCount>
launcher_cards(
    int width,
    int height)
{
    const bool portrait =
        height > width;

    if (portrait) {

        constexpr int kCardWidth = 212;

        constexpr int kCardHeight = 254;

        constexpr int kColumnGap = 16;

        const int left =
            (width -
             kCardWidth * 2 -
             kColumnGap) / 2;

        constexpr int kTopRowY =
            154 + kPortraitContentOffsetY;

        constexpr int kBottomRowY =
            414 + kPortraitContentOffsetY;

        return {{

            {
                StickyAppId::DesktopPet,
                left,
                kTopRowY,
                kCardWidth,
                kCardHeight,
                kTopRowY + 10,
                kTopRowY + 200
            },

            {
                StickyAppId::Pomodoro,
                left + kCardWidth + kColumnGap,
                kTopRowY,
                kCardWidth,
                kCardHeight,
                kTopRowY + 10,
                kTopRowY + 200
            },

            {
                StickyAppId::StatusBoard,
                left,
                kBottomRowY,
                kCardWidth,
                kCardHeight,
                kBottomRowY + 10,
                kBottomRowY + 200
            },

            {
                StickyAppId::BookOfAnswers,
                left + kCardWidth + kColumnGap,
                kBottomRowY,
                kCardWidth,
                kCardHeight,
                kBottomRowY + 10,
                kBottomRowY + 200
            }

        }};
    }

    constexpr int kCardWidth = 184;

    constexpr int kCardHeight = 300;

    constexpr int kGap = 12;

    const int left =
        (width -
         kCardWidth * 4 -
         kGap * 3) / 2;

    constexpr int kTop =
        124 + kLandscapeContentOffsetY;

    return {{

        {
            StickyAppId::DesktopPet,
            left,
            kTop,
            kCardWidth,
            kCardHeight,
            kTop + 22,
            kTop + 212
        },

        {
            StickyAppId::Pomodoro,
            left + (kCardWidth + kGap),
            kTop,
            kCardWidth,
            kCardHeight,
            kTop + 22,
            kTop + 212
        },

        {
            StickyAppId::StatusBoard,
            left + (kCardWidth + kGap) * 2,
            kTop,
            kCardWidth,
            kCardHeight,
            kTop + 22,
            kTop + 212
        },

        {
            StickyAppId::BookOfAnswers,
            left + (kCardWidth + kGap) * 3,
            kTop,
            kCardWidth,
            kCardHeight,
            kTop + 22,
            kTop + 212
        }

    }};
}

// ======================================================
// SECONDARY LAUNCHER CARDS
// ======================================================

std::array<LauncherCard, 2> secondary_launcher_cards(int width, int height)
{
    const auto positions = launcher_cards(width, height);
    LauncherCard mood = positions[0];
    mood.app = StickyAppId::MoodTracker;
    LauncherCard garden = positions[1];
    garden.app = StickyAppId::HabitGarden;
    return {mood, garden};
}

// ======================================================
// APPLICATION LABELS
// ======================================================

LauncherLabel app_label(
    StickyAppId app)
{
    switch (app) {

    case StickyAppId::DesktopPet:

        return {"Pet", nullptr};

    case StickyAppId::Pomodoro:

        return {"Pomodoro", "Time"};

    case StickyAppId::StatusBoard:

        return {"Status", "Board"};

    case StickyAppId::BookOfAnswers:

        return {"Answers of", "book"};

    case StickyAppId::MoodTracker:

        return {"Mood", "Tracker"};

    case StickyAppId::HabitGarden:
        return {"Habit", "Garden"};
    }

    return {"App", nullptr};
}


// ======================================================
// APPLICATION STICKER ASSETS
// ======================================================

AppLauncherAssetId launcher_asset_id(
    StickyAppId app)
{
    switch (app) {

    case StickyAppId::DesktopPet:
        return AppLauncherAssetId::Pet;

    case StickyAppId::Pomodoro:
        return AppLauncherAssetId::Focus;

    case StickyAppId::StatusBoard:
        return AppLauncherAssetId::Status;

    case StickyAppId::BookOfAnswers:
        return AppLauncherAssetId::Answers;

    case StickyAppId::MoodTracker:
        return AppLauncherAssetId::MoodTracker;

    case StickyAppId::HabitGarden:
        return AppLauncherAssetId::HabitGarden;
    }

    return AppLauncherAssetId::Pet;
}

// ======================================================
// DRAW APPLICATION STICKER
// ======================================================

void draw_sticker(
    Canvas &canvas,
    StickyAppId app,
    int center_x,
    int top,
    bool active)
{
    const AppLauncherStickerAsset &asset =
        app_launcher_sticker_asset(
            launcher_asset_id(app));

    const int x =
        center_x -
        static_cast<int>(
            asset.black.width) / 2;

    if (active) {

        pixel_asset_draw(
            canvas,
            x,
            top,
            asset.selection,
            1,
            GrayLevel::Black);
    }

    pixel_asset_draw(
        canvas,
        x,
        top,
        asset.gray,
        1,
        GrayLevel::LightGray);

    pixel_asset_draw(
        canvas,
        x,
        top,
        asset.black,
        1,
        GrayLevel::Black);
}

// ======================================================
// SELECTION MARKER
// ======================================================

void draw_selection_marker(
    Canvas &canvas,
    int center_x,
    int center_y)
{
    canvas.fill_rect(
        center_x - 2,
        center_y - 8,
        5,
        17,
        GrayLevel::Black);

    canvas.fill_rect(
        center_x - 8,
        center_y - 2,
        17,
        5,
        GrayLevel::Black);

    canvas.fill_rect(
        center_x - 4,
        center_y - 4,
        9,
        9,
        GrayLevel::Black);
}

// ======================================================
// ORIGINAL BEVELED LABEL DESIGN
// ======================================================

void draw_beveled_label(
    Canvas &canvas,
    int x,
    int y,
    int width,
    int height,
    bool active)
{
    constexpr int kCut = 6;

    if (active) {

        canvas.fill_rect(
            x + kCut,
            y,
            width - kCut * 2,
            height,
            GrayLevel::Black);

        canvas.fill_rect(
            x,
            y + kCut,
            width,
            height - kCut * 2,
            GrayLevel::Black);

        return;
    }

    canvas.draw_line(
        x + kCut,
        y,
        x + width - kCut - 1,
        y,
        GrayLevel::Black);

    canvas.draw_line(
        x + width - kCut - 1,
        y,
        x + width - 1,
        y + kCut,
        GrayLevel::Black);

    canvas.draw_line(
        x + width - 1,
        y + kCut,
        x + width - 1,
        y + height - kCut - 1,
        GrayLevel::Black);

    canvas.draw_line(
        x + width - 1,
        y + height - kCut - 1,
        x + width - kCut - 1,
        y + height - 1,
        GrayLevel::Black);

    canvas.draw_line(
        x + width - kCut - 1,
        y + height - 1,
        x + kCut,
        y + height - 1,
        GrayLevel::Black);

    canvas.draw_line(
        x + kCut,
        y + height - 1,
        x,
        y + height - kCut - 1,
        GrayLevel::Black);

    canvas.draw_line(
        x,
        y + height - kCut - 1,
        x,
        y + kCut,
        GrayLevel::Black);

    canvas.draw_line(
        x,
        y + kCut,
        x + kCut,
        y,
        GrayLevel::Black);
}

// ======================================================
// LABEL TEXT
// ======================================================

void draw_centered_label_text(
    Canvas &canvas,
    int x,
    int y,
    int width,
    int height,
    const LauncherLabel &label,
    GrayLevel color)
{
    constexpr int kScale = 2;

    constexpr int kLineGap = 5;

    const TextInkBounds first =
        text_ink_bounds(
            label.first_line,
            kScale);

    const bool two_lines =
        label.second_line != nullptr;

    const TextInkBounds second =

        two_lines

            ? text_ink_bounds(
                label.second_line,
                kScale)

            : TextInkBounds{
                0, 0, 0, 0
              };

    const int content_height =

        two_lines

            ? first.height +
                kLineGap +
                second.height

            : first.height;

    const int content_top =
        y +
        (height - content_height) / 2;

    const int first_x =
        x +
        (width - first.width) / 2 -
        first.left;

    const int first_y =
        content_top -
        first.top;

    canvas.draw_text(
        first_x,
        first_y,
        label.first_line,
        kScale,
        color);

    if (!two_lines) {

        return;
    }

    const int second_x =
        x +
        (width - second.width) / 2 -
        second.left;

    const int second_y =
        content_top +
        first.height +
        kLineGap -
        second.top;

    canvas.draw_text(
        second_x,
        second_y,
        label.second_line,
        kScale,
        color);
}

// ======================================================
// ORIGINAL TITLE DECORATIONS
// ======================================================

void draw_title_divider(
    Canvas &canvas,
    int y)
{
    const int half_width =
        canvas.height() > canvas.width()
            ? 154
            : 204;

    const int center_x =
        canvas.width() / 2;

    for (int x = center_x - half_width;
         x <= center_x + half_width;
         x += 12) {

        canvas.fill_rect(
            x,
            y,
            3,
            3,
            GrayLevel::Black);
    }

    canvas.fill_rect(
        center_x - 4,
        y - 3,
        9,
        9,
        GrayLevel::Black);
}

void draw_title_sparkle(
    Canvas &canvas,
    int center_x,
    int center_y)
{
    canvas.fill_rect(
        center_x,
        center_y - 6,
        2,
        14,
        GrayLevel::Black);

    canvas.fill_rect(
        center_x - 6,
        center_y,
        14,
        2,
        GrayLevel::Black);

    canvas.fill_rect(
        center_x - 2,
        center_y - 2,
        6,
        6,
        GrayLevel::Black);
}

// ======================================================
// APPLICATION CARD
// ======================================================

void draw_card(
    Canvas &canvas,
    const LauncherCard &card,
    StickyAppId current_app)
{
    const bool active =
        card.app == current_app;

    const int center_x =
        card.x + card.width / 2;

    const bool portrait =
        canvas.height() >
        canvas.width();

    const int label_width =
        portrait ? 190 : 176;

    constexpr int kLabelHeight = 54;

    const int label_x =
        center_x - label_width / 2;

    draw_sticker(
        canvas,
        card.app,
        center_x,
        card.asset_y,
        active);

    if (active) {

        draw_selection_marker(
            canvas,
            card.x + 14,
            card.asset_y + 8);
    }

    draw_beveled_label(
        canvas,
        label_x,
        card.label_y,
        label_width,
        kLabelHeight,
        active);

    draw_centered_label_text(
        canvas,
        label_x,
        card.label_y,
        label_width,
        kLabelHeight,
        app_label(card.app),
        active
            ? GrayLevel::White
            : GrayLevel::Black);
}

// ======================================================
// PAGINATION ARROWS
// ======================================================

void draw_page_arrow(
    Canvas &canvas,
    int center_x,
    int center_y,
    bool points_right)
{
    const int direction =
        points_right ? 1 : -1;

    const int tip_x =
        center_x + direction * 13;

    const int tail_x =
        center_x - direction * 13;

    for (int offset = 0;
         offset < 2;
         ++offset) {

        canvas.draw_line(
            tail_x,
            center_y + offset,
            tip_x,
            center_y + offset,
            GrayLevel::Black);

        canvas.draw_line(
            tip_x,
            center_y + offset,
            tip_x - direction * 10,
            center_y - 10 + offset,
            GrayLevel::Black);

        canvas.draw_line(
            tip_x,
            center_y + offset,
            tip_x - direction * 10,
            center_y + 10 + offset,
            GrayLevel::Black);
    }
}

// ======================================================
// PAGE INDICATORS
// ======================================================

void draw_pagination(
    Canvas &canvas,
    uint8_t current_page)
{
    const int center_x =
        canvas.width() / 2;

    const int center_y =
        canvas.height() - 23;

    constexpr int radius = 6;

    for (uint8_t page = 0U;
         page < kLauncherPageCount;
         ++page) {

        const int x =
            center_x - 13 +
            static_cast<int>(page) * 26;

        if (page == current_page) {

            canvas.fill_circle(
                x,
                center_y,
                radius,
                GrayLevel::Black);

        } else {

            canvas.draw_circle(
                x,
                center_y,
                radius,
                GrayLevel::Black);
        }
    }

    if (current_page > 0U) {

        draw_page_arrow(
            canvas,
            50,
            center_y,
            false);
    }

    if (current_page + 1U <
        kLauncherPageCount) {

        draw_page_arrow(
            canvas,
            canvas.width() - 50,
            center_y,
            true);
    }
}

// ======================================================
// TOUCH TARGET HELPER
// ======================================================

bool contains(
    const LauncherCard &card,
    int x,
    int y)
{
    return x >= card.x &&

           y >= card.y &&

           x < card.x + card.width &&

           y < card.y + card.height;
}

}  // namespace

// ======================================================
// MAIN LAUNCHER RENDERING
// ======================================================

void app_page_render_launcher(
    Canvas &canvas,
    StickyAppId current_app,
    uint8_t page)
{
    if (page >= kLauncherPageCount) {

        page = 0U;
    }

    canvas.clear(
        GrayLevel::White);

    const bool portrait =
        canvas.height() >
        canvas.width();

    const int title_y =
        portrait

            ? 58 + kPortraitContentOffsetY

            : 30 + kLandscapeContentOffsetY;

    const int sparkle_y =
        portrait

            ? 77 + kPortraitContentOffsetY

            : 49 + kLandscapeContentOffsetY;

    const int divider_y =
        portrait

            ? 110 + kPortraitContentOffsetY

            : 82 + kLandscapeContentOffsetY;

    draw_centered_text(
        canvas,
        canvas.width() / 2,
        title_y,
        "CHOOSE AN APP",
        4);

    constexpr int title_sparkle_offset =
        190;

    draw_title_sparkle(
        canvas,
        canvas.width() / 2 -
            title_sparkle_offset,
        sparkle_y);

    draw_title_sparkle(
        canvas,
        canvas.width() / 2 +
            title_sparkle_offset,
        sparkle_y);

    draw_title_divider(
        canvas,
        divider_y);

    // ==================================================
    // PAGE ONE - ORIGINAL APPLICATIONS
    // ==================================================

    if (page == 0U) {

        const auto cards =
            launcher_cards(
                canvas.width(),
                canvas.height());

        for (const LauncherCard &card : cards) {

            draw_card(
                canvas,
                card,
                current_app);
        }
    }

    // ==================================================
    // PAGE TWO - PERSONAL WELLBEING APPLICATIONS
    // ==================================================

    else if (page == 1U) {

        for (const LauncherCard &card : secondary_launcher_cards(canvas.width(), canvas.height())) {
            draw_card(canvas, card, current_app);
        }
    }

    draw_pagination(
        canvas,
        page);

#if STICKY_ONBOARDING_TEST_MODE

    const int guide_x =
        canvas.width() - 28;

    const int guide_y =
        portrait ? 112 : 74;

    canvas.draw_circle(
        guide_x,
        guide_y,
        14);

    draw_centered_text(
        canvas,
        guide_x,
        guide_y - 8,
        "?",
        2);

#endif
}

// ======================================================
// APPLICATION SELECTION
// ======================================================

bool app_page_launcher_app_at(
    int width,
    int height,
    int x,
    int y,
    StickyAppId &selected_app,
    uint8_t page)
{
    if (page == 0U) {

        const auto cards =
            launcher_cards(
                width,
                height);

        for (const LauncherCard &card : cards) {

            if (contains(
                    card,
                    x,
                    y)) {

                selected_app =
                    card.app;

                return true;
            }
        }

    } else if (page == 1U) {

        for (const LauncherCard &card : secondary_launcher_cards(width, height)) {
            if (contains(card, x, y)) {
                selected_app = card.app;
                return true;
            }
        }
    }

    return false;
}

// ======================================================
// PAGINATION TOUCH TARGETS
// ======================================================

LauncherPageAction app_page_launcher_navigation_at(
    int width,
    int height,
    int x,
    int y,
    uint8_t current_page)
{
    if (x < 0 ||
        x >= width ||
        y < height - 26 ||
        y >= height) {

        return LauncherPageAction::None;
    }

    if (x <= 100 &&
        current_page > 0U) {

        return
            LauncherPageAction::PreviousPage;
    }

    if (x >= width - 100 &&
        current_page + 1U <
            kLauncherPageCount) {

        return
            LauncherPageAction::NextPage;
    }

    const int center_x =
        width / 2;

    // Page indicator dots are also tappable.

    if (x >= center_x - 27 &&
        x < center_x &&
        current_page > 0U) {

        return
            LauncherPageAction::PreviousPage;
    }

    if (x >= center_x &&
        x <= center_x + 27 &&
        current_page + 1U <
            kLauncherPageCount) {

        return
            LauncherPageAction::NextPage;
    }

    return LauncherPageAction::None;
}

// ======================================================
// ORIGINAL TUTORIAL HIT TARGET
// ======================================================

bool app_page_launcher_tutorial_at(
    int width,
    int height,
    int x,
    int y)
{
#if STICKY_ONBOARDING_TEST_MODE

    const bool portrait =
        height > width;

    const int center_y =
        portrait ? 112 : 74;

    return x >= width - 78 &&

           y >= center_y - 44 &&

           y < center_y + 44;

#else

    (void)width;
    (void)height;

    (void)x;
    (void)y;

    return false;

#endif
}
