#include "Game/UI/uiMapMarker.h"

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"

namespace uking::ui {

// NON_MATCHING: field resets use literal constants instead of the original's shared default-value
// globals, so store widths and scheduling differ; the reset values are identical.
MapMarker::~MapMarker() {
    mScale = -1.0f;
    mIconEntry = nullptr;
    mParent = nullptr;
    mKind = 0x2d;
    mIconKind = 0x19;
    mIconType = 0x21;
    mPos = sead::Vector3f(-99999.0f, 0.0f, 0.0f);
    mScreenPos = sead::Vector2f(-99999.0f, 0.0f);
    mFlags = 0;
    mMapAreaNumPrev = -1;
    mMapAreaNum = -1;
    mMapAreaName = nullptr;
}

// NON_MATCHING: same as MapMarker::~MapMarker, with the inlined base resets scheduled differently.
MapMarkerWithLocation::~MapMarkerWithLocation() {
    mLocationIconEntry = nullptr;
    mData = nullptr;
    mAreaVisibility = 0;
}

// NON_MATCHING: same resets as the original, but the empty-string assignment and the inlined base
// destructors are scheduled differently.
MapMarkerDungeon::~MapMarkerDungeon() {
    mName = sead::SafeString::cEmptyString;
    mDungeonNum = -1;
    mOpenFlag = ksys::gdt::InvalidHandle;
    mClearFlag = ksys::gdt::InvalidHandle;
    mTreasureFlag = ksys::gdt::InvalidHandle;
}

void MapMarkerDungeon::clearStateFlags() {
    if (!(mFlags & 0x8))
        mFlags &= ~0x7566u;
    mFlags &= ~0x150008u;
}

void MapMarkerDungeon::updateVisibilityOnFlagChange() {
    mFlags = (mFlags & 0x8000) ? (mFlags | 0x80) : (mFlags & ~0x80u);
}

void MapMarkerDungeon::applyFlag200State() {
    if (!(mFlags & 0x1))
        return;
    setFlag200AndQueueChange((mFlags >> 17) & 1);
}

bool MapMarkerDungeon::isDungeonEntered() const {
    return ksys::gdt::isDungeonEntered(mName, false);
}

void MapMarkerDungeon::updateVisibility() {
    if (!mData)
        return;

    const s32 visibility = mData->mVisibility;
    mAreaVisibility = visibility;
    mFlags = (visibility > 0) ? (mFlags | 0x8000) : (mFlags & ~0x8000u);
    setVisible((mFlags >> 15) & 1);
    mFlags = (mFlags & 0x8000) ? (mFlags | 0x80) : (mFlags & ~0x80u);
}

void MapMarkerDungeon::initFlagStates() {
    mFlags &= ~0x10000u;

    if (mData) {
        const s32 visibility = mData->mVisibility;
        mAreaVisibility = visibility;
        mFlags = (visibility > 0) ? (mFlags | 0x8000) : (mFlags & ~0x8000u);
        setVisible((mFlags >> 15) & 1);
        mFlags = (mFlags & 0x8000) ? (mFlags | 0x80) : (mFlags & ~0x80u);
    }

    mFlags &= ~0x140000u;

    if (mOpenFlag != ksys::gdt::InvalidHandle) {
        const bool value = ksys::gdt::getFlagGenericBool(mOpenFlag);
        mFlags = value ? (mFlags | 0x20000) : (mFlags & ~0x20000u);
    }
    if (mClearFlag != ksys::gdt::InvalidHandle) {
        const bool value = ksys::gdt::getFlagGenericBool(mClearFlag);
        mFlags = value ? (mFlags | 0x80000) : (mFlags & ~0x80000u);
    }
    if (mTreasureFlag != ksys::gdt::InvalidHandle) {
        const bool value = ksys::gdt::getFlagGenericBool(mTreasureFlag);
        mFlags = value ? (mFlags | 0x200000) : (mFlags & ~0x200000u);
    }
}

}  // namespace uking::ui
