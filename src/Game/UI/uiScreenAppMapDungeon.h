#pragma once

#include "Game/UI/uiScreenEx.h"

namespace uking::ui {

/// The map app's dungeon mode (the 3D dungeon map). Not decompiled yet; only the interface needed
/// by the camera app is declared here.
class ScreenAppMapDungeon : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenAppMapDungeon, ScreenEx)
};

/// @return whether the dungeon map's dynamic picture texture has finished loading.
bool isAppMapDungeonPictureReleased(ScreenAppMapDungeon* screen);

}  // namespace uking::ui
