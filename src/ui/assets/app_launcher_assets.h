
#pragma once

#include <cstdint>

#include "pixel_asset.h"

enum class AppLauncherAssetId : uint8_t {
    Pet,
    Focus,
    Status,
    Answers,
    MoodTracker,
    HabitGarden,
};

struct AppLauncherStickerAsset {
    PixelAsset selection;
    PixelAsset gray;
    PixelAsset black;
};

const AppLauncherStickerAsset &app_launcher_sticker_asset(
    AppLauncherAssetId id);
