#include "Game/UI/uiMapMarkerPlayer.h"

#include "Game/UI/uiPaMapPart.h"
#include "Game/UI/uiScreenAppMap.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::ui {

// NON_MATCHING: the base resets copy the default positions through the GOT one component
// at a time, changing the store pairs around the area IDs.
MapMarkerPlayer::~MapMarkerPlayer() {
    mAreaId = -1;
    mPrevAreaId = -1;
}

void MapMarkerPlayer::updateVisibility() {
    setVisible(true);
}

// NON_MATCHING: the map part uses a different static base and the coordinate comparison
// branches are reordered. The icon kind stays in a register and its low six bits select
// a bit to test instead of shifting the mask by a spilled index.
void MapMarkerPlayer::updateScreenPos() {
    if (!sPaMapPart)
        return;

    // Unlike ordinary markers, the player tracks the map even when not focused.
    sead::Vector2f screen_pos{0.0f, 0.0f};
    sPaMapPart->worldPosToScreenPos(mPos, &screen_pos);
    if (screen_pos.x != mScreenPos.x || screen_pos.y != mScreenPos.y) {
        mFlags |= 0x4000;
        mScreenPos = screen_pos;
    }

    constexpr u64 map_radius_icon_kinds = 0x0141d000;
    if (!(map_radius_icon_kinds & (1ull << (u32(mIconKind) & 0x3f))))
        return;

    auto* screen = eui::ScreenMgr::instance()->getScreen(0x2a);
    auto* app_map = sead::DynamicCast<ScreenAppMap>(screen);
    if (!app_map || !app_map->isPosWithinMapRadius(mPos))
        clampScreenPosToMapRadius();
}

void MapMarkerPlayer::applyFlag200State() {
    setFlag200AndQueueChange(true);
}

}  // namespace uking::ui
