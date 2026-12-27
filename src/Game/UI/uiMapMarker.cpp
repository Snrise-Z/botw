#include "Game/UI/uiMapMarker.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiAppMapIconPart.h"
#include "Game/UI/uiMapAppDataMgr.h"
#include "Game/UI/uiMapIconEntry.h"
#include "Game/UI/uiMapMarkerDungeon.h"
#include "Game/UI/uiMapMarkerHeroDungeon.h"
#include "Game/UI/uiMapMarkerMapPin.h"
#include "Game/UI/uiMapMarkerMapStamp.h"
#include "Game/UI/uiMapMarkerRemains.h"
#include "Game/UI/uiMapMarkerStartPoint.h"
#include "Game/UI/uiMapMarkerWithLocation.h"
#include "Game/UI/uiPaMapPart.h"
#include "Game/UI/uiScreenAppMap.h"
#include "KingSystem/Ecosystem/ecoSystem.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::ui {

sead::Vector3f sDefaultMarkerPos(-100000.0f, 0.0f, 0.0f);
sead::Vector2f sDefaultMarkerScreenPos(-100000.0f, 0.0f);

bool sIsMapDemoType0 = false;
bool sIsMapDemoActive = false;

// The map pane part and the icon part the map app currently shows. Written by
// MapAppDataMgr::cacheAppMapControls, which is not decompiled yet.
PaMapPart* sPaMapPart = nullptr;
AppMapIconPart* sAppMapIconPart = nullptr;

// The icon kinds whose screen position is kept inside the map radius; they are also always
// focused when the map position is computed from the map radius.
static constexpr u64 cMapRadiusIconKindMask = 0x0141d000;

void MapMarker::updateVisibility() {}

void MapMarker::updateVisibilityOnFlagChange() {}

void MapMarker::updatePos() {}

void MapMarker::updatePosOnMap() {}

void MapMarker::applyFlag200State() {}

void MapMarker::updateNameText() {}

void MapMarker::resetState() {
    mFlags &= ~0x777fu;
    updateVisibility();
    calcVisible();
}

void MapMarker::refreshVisibilityOnFlagChange() {
    updateVisibilityOnFlagChange();
    calcVisible();
}

void MapMarker::refreshPos() {
    updatePos();
    updateFocus();
}

void MapMarker::refreshPosOnMap() {
    updatePosOnMap();
    updateFocusOnMap();
}

void MapMarker::refreshScreenPos() {
    updateScreenPos();
    applyFlag200State();
}

void MapMarker::clearStateFlags() {
    if (!(mFlags & 0x8))
        mFlags &= ~0x7566u;
    mFlags &= ~0x8u;
}

s32 MapMarker::getKind() {
    if (!(mFlags & 0x800) && mKind != 0x2a)
        return 3;
    return (mFlags >> 9) & 1;
}

// NON_MATCHING: same logic; the original spills the icon kind to the stack and keeps the map
// manager instance in a different register, so the instruction schedule differs.
void MapMarker::updateFocus() {
    const u32 flags = mFlags;
    mFlags &= ~0x7u;

    if (flags & 0x10) {
        auto* mgr = MapAppDataMgr::instance();
        const s32 icon_kind = mIconKind;
        if (MapAppDataMgr::sIconKindVisibleByArea[mgr->mCurrentMapArea][icon_kind] != 0 &&
            mgr->mMapAreaChangeTimer < 0) {
            if (mgr->mMapScrollEnabled != 0)
                updateFocusInMapRect();
            else
                updateFocusInMapRadius();

            if (auto* anim = mParent)
                mScale = anim->mFrame;
            return;
        }
    }

    setFocused(false);
    if (auto* anim = mParent)
        mScale = anim->mFrame;
}

// NON_MATCHING: same logic; the original spills the icon kind to the stack and allocates the
// animation transform and map manager to different registers, so the instruction schedule differs.
void MapMarker::updateFocusOnMap() {
    if ((mFlags >> 4) & 1) {
        auto* mgr = MapAppDataMgr::instance();
        const s32 icon_kind = mIconKind;
        if (MapAppDataMgr::sIconKindVisibleByArea[mgr->mCurrentMapArea][icon_kind] == 0 ||
            mgr->mMapAreaChangeTimer >= 0) {
            setFocused(false);
        } else if (mgr->mMapScrollEnabled == 0) {
            updateFocusInMapRadius();
        } else {
            updateFocusInMapRect();
        }
    }

    auto* anim = mParent;
    if ((mFlags & 1) == 0) {
        if (anim && mScale >= 0.0f && anim->mFrame != mScale && anim->mFrame == 0.0f)
            mFlags |= 0x4;
    } else if (anim) {
        if (anim->mFlags & 1) {
            if (anim->mFrame == 0.0f) {
                setFocused(false);
                mFlags = (mFlags & ~0x42u) | 0x40u;
            } else if (anim->mFrame == static_cast<f32>(anim->GetFrameSize())) {
                mFlags |= 0x40;
            }
        } else if (mScale >= 0.0f && anim->mFrame != mScale &&
                   anim->mFrame == static_cast<f32>(anim->GetFrameSize())) {
            mFlags |= 0x4;
        }
    }

    if (anim)
        mScale = anim->mFrame;

    if (mFlags & 0x44) {
        auto* mgr = MapAppDataMgr::instance();
        if (auto* node = mgr->findChangedMarker(this))
            mgr->mChangedMarkers.erase(node);
        mgr->mChangedMarkers.emplaceBack(this);
    }

    if ((~mFlags & 0x60u) == 0)
        mFlags &= ~0x40u;
    if ((~mFlags & 0x42u) == 0)
        mFlags &= ~0x40u;

    if ((mFlags & 0x10) == 0 && ((mFlags & 0x41) == 0x40 || (mFlags & 5) == 4)) {
        auto* mgr = MapAppDataMgr::instance();
        if (auto* node = mgr->findVisibleMarker(this))
            mgr->mVisibleMarkers.erase(node);
    }
}

// NON_MATCHING: same logic; the original spills the icon kind to the stack before the bit test and
// therefore uses a different frame layout.
void MapMarker::updateFocusInMapRadius() {
    const s32 icon_kind = mIconKind;
    if ((cMapRadiusIconKindMask >> icon_kind) & 1) {
        setFocused(true);
        return;
    }

    auto* screen = eui::ScreenMgr::instance()->getScreen(0x2a);
    auto* app_map = sead::DynamicCast<ScreenAppMap>(screen);
    if (app_map && app_map->isPosWithinMapRadius(mPos))
        setFocused(true);
    else
        setFocused(false);
}

// NON_MATCHING: same logic; the bounds comparison operands are evaluated and the branches are laid
// out in a different order.
void MapMarker::updateFocusInMapRect() {
    auto* mgr = MapAppDataMgr::instance();
    if (mgr->mMapBounds.getMin().x <= mPos.x && mPos.x <= mgr->mMapBounds.getMax().x &&
        mgr->mMapBounds.getMin().y <= mPos.z && mPos.z <= mgr->mMapBounds.getMax().y) {
        setFocused(true);
    } else {
        setFocused(false);
    }
}

// NON_MATCHING: the inlined rectangle test groups the two Z comparisons before loading
// the focus callback, instead of branching to a separate upper-bound test.
void MapMarkerMapStamp::updateFocusInMapRect() {
    MapMarker::updateFocusInMapRect();
    if (sIsMapDemoType0)
        setFocused(false);
}

// NON_MATCHING: as for stamps, the compiler groups the two Z comparisons before loading
// the focus callback instead of branching to a separate upper-bound test.
void MapMarkerMapPin::updateFocusInMapRect() {
    MapMarker::updateFocusInMapRect();
    if (sIsMapDemoType0)
        setFocused(false);
}

// NON_MATCHING: same logic; the active map part is reached through a different base address and the
// screen position comparison branches are laid out in a different order.
void MapMarker::updateScreenPos() {
    auto* map_part = sPaMapPart;
    if (!map_part)
        return;

    if (!(mFlags & 1))
        return;

    sead::Vector2f screen_pos;
    map_part->worldPosToScreenPos(mPos, &screen_pos);

    if (screen_pos.x != mScreenPos.x || screen_pos.y != mScreenPos.y) {
        mFlags |= 0x4000;
        mScreenPos = screen_pos;
    }

    if (!((cMapRadiusIconKindMask >> mIconKind) & 1))
        return;

    auto* screen = eui::ScreenMgr::instance()->getScreen(0x2a);
    auto* app_map = sead::DynamicCast<ScreenAppMap>(screen);
    if (!(app_map && app_map->isPosWithinMapRadius(mPos)))
        clampScreenPosToMapRadius();
}

// NON_MATCHING: same logic; the compiler inverts the screen position comparison branch.
void MapMarker::clampScreenPosToMapRadius() {
    auto* screen = eui::ScreenMgr::instance()->getScreen(0x2a);
    auto* app_map = sead::DynamicCast<ScreenAppMap>(screen);
    if (!app_map)
        return;

    sead::Vector2f pos = mScreenPos;
    app_map->scaleDirToMapRadius(&pos);

    if (pos.x != mScreenPos.x || pos.y != mScreenPos.y) {
        mFlags |= 0x4000;
        mScreenPos = pos;
    }
}

// NON_MATCHING: same logic; the compiler merges the icon entry and parent member stores into a
// store pair and selects a different member addressing mode.
void MapMarker::setIconEntry(MapIconEntry* entry) {
    if (entry) {
        auto* layout = entry->mLayout;
        entry->mOwnerMarker = this;
        mParent = layout ? layout->mAnimatorIn : nullptr;
        mScale = -1.0f;
        mFlags |= 0x4000;
        mIconEntry = entry;
        return;
    }

    if (mIconEntry) {
        mIconEntry->mOwnerMarker = nullptr;
        mIconEntry->detachFromParent();
    }
    mScale = -1.0f;
    mParent = nullptr;
    mIconEntry = nullptr;
}

// NON_MATCHING: same logic; the compiler saves an extra callee-saved register and pairs the icon
// entry and parent member stores, so the prologue and the member addressing differ.
void MapMarker::detachIconEntry() {
    if (auto* entry = mIconEntry) {
        entry->mOwnerMarker = nullptr;
        entry->detachFromParent();
    }
    mScale = -1.0f;
    mIconEntry = nullptr;
    mParent = nullptr;
}

void MapMarkerWithLocation::setIconEntry(MapIconEntry* entry) {
    if (entry) {
        entry->mOwnerMarker = this;
    } else if (mLocationIconEntry) {
        mLocationIconEntry->mOwnerMarker = nullptr;
        mLocationIconEntry->detachFromParent();
    }
    mLocationIconEntry = entry;
}

// NON_MATCHING: the inlined base detach keeps the primary entry's address in a register
// and loads the location entry after clearing the primary entry and animator.
void MapMarkerWithLocation::detachIconEntry() {
    MapMarker::detachIconEntry();
    setIconEntry(nullptr);
}

bool MapMarker::isVillageIcon() const {
    return mIconType == 0;
}

bool MapMarker::isIconExceptPointGuideAndMapName() const {
    if (mIconType > 0x1f)
        return false;
    return (0xfe7fffffu >> mIconType) & 1;
}

bool MapMarker::isStaticLocationIcon() const {
    return mIconType < 0x12;
}

// NON_MATCHING: same logic; the position comparison operands are evaluated in a different order and
// the ecosystem instance and area name are kept in different registers, so the instruction schedule
// differs.
void MapMarker::setPos(const sead::Vector3f& pos) {
    if (mPos.x != pos.x || mPos.y != pos.y || mPos.z != pos.z) {
        mFlags |= 0x4000;
        mPos = pos;
    }

    auto* eco = ksys::eco::Ecosystem::instance();
    const s32 area = eco->getMapTowerArea(pos.x, pos.z);
    if (area != mMapAreaNum) {
        mFlags |= 0x1000;
        mMapAreaNum = area;
    }

    const s32 field_area = eco->getFieldMapArea(pos.x, pos.z);
    if (field_area == -1)
        return;

    const char* name = nullptr;
    eco->getAreaNameByNum(field_area, &name);
    if (!name)
        return;

    if (mMapAreaName && sead::SafeString(name) == sead::SafeString(mMapAreaName))
        return;

    mMapAreaName = name;
    mFlags |= 0x2000;
}

// NON_MATCHING: same logic; the compiler schedules the list node allocation and item store of
// ObjList::emplaceBack differently and keeps the manager instance in a different register.
void MapMarker::setFocused(bool focused) {
    setFocusedFlag(focused);

    if ((mFlags & 0x3) != 0x3)
        return;

    auto* mgr = MapAppDataMgr::instance();
    if (auto* node = mgr->findFocusedMarker(this))
        mgr->mFocusedMarkers.erase(node);
    mgr->mFocusedMarkers.emplaceBack(this);
}

void MapMarker::forceSetVisible(bool visible) {
    mFlags |= 0x8;
    setVisible(visible);
}

// NON_MATCHING: same logic; the compiler keeps the manager instance, the list nodes and the erase
// target in different registers, so the instruction schedule differs.
void MapMarker::setVisible(bool visible) {
    setVisibleFlag(visible);

    if ((mFlags & 0x30) == 0x30) {
        auto* mgr = MapAppDataMgr::instance();
        if (auto* node = mgr->findVisibleMarker(this)) {
            mgr->mVisibleMarkers.erase(node);
            mgr->mVisibleMarkers.emplaceBack(this);
        } else {
            mgr->mVisibleMarkers.emplaceBack(this);
        }
    } else if ((mFlags & 0x31) == 0x20) {
        auto* mgr = MapAppDataMgr::instance();
        if (auto* node = mgr->findVisibleMarker(this))
            mgr->mVisibleMarkers.erase(node);
    }
}

// NON_MATCHING: same logic; the compiler schedules the list node allocation and item store of
// ObjList::emplaceBack differently and keeps the manager instance in a different register.
void MapMarker::setFlag200AndQueueChange(bool value) {
    if (value == static_cast<bool>((mFlags >> 9) & 1))
        mFlags &= ~0x400u;
    else
        mFlags |= 0x400;

    if (!value)
        mFlags &= ~0x200u;
    else
        mFlags |= 0x200;

    if (!(mFlags & 0x400))
        return;

    auto* mgr = MapAppDataMgr::instance();
    if (auto* node = mgr->findChangedMarker(this))
        mgr->mChangedMarkers.erase(node);
    mgr->mChangedMarkers.emplaceBack(this);
}

// NON_MATCHING: same logic; the compiler keeps the manager instance, the list nodes and the erase
// target in different registers, so the instruction schedule differs.
void MapMarker::setVisibleFlag(bool visible) {
    if (visible == static_cast<bool>((mFlags >> 4) & 1))
        mFlags &= ~0x20u;
    else
        mFlags |= 0x20;

    if (!visible)
        mFlags &= ~0x10u;
    else
        mFlags |= 0x10;

    if ((mFlags & 0x28) != 0x20)
        return;

    auto* mgr = MapAppDataMgr::instance();
    if (auto* node = mgr->findChangedMarker(this))
        mgr->mChangedMarkers.erase(node);
    mgr->mChangedMarkers.emplaceBack(this);
}

// Icon kind and type for each marker kind, also used by MapAppDataMgr::initMapMarkerCounts.
static const s32 sMarkerIconKinds[][2] = {
    {0x0, 0x0},   {0x1, 0x1},   {0x2, 0x2},   {0x3, 0x3},   {0x4, 0x4},   {0x5, 0x5},
    {0x6, 0x6},   {0x7, 0x7},   {0x7, 0x8},   {0x7, 0x9},   {0x7, 0xa},   {0x8, 0xb},
    {0x8, 0xc},   {0x8, 0xd},   {0x8, 0xe},   {0x8, 0xf},   {0x9, 0x10},  {0xb, 0x12},
    {0xc, 0x13},  {0xd, 0x14},  {0xe, 0x15},  {0xf, 0x16},  {0x10, 0x17}, {0x11, 0x18},
    {0x12, 0x19}, {0x13, 0x1a}, {0x14, 0x1b}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c},
    {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c},
    {0x15, 0x1c}, {0x16, 0x1d}, {0x16, 0x1d}, {0x16, 0x1d}, {0x16, 0x1d}, {0x16, 0x1d},
    {0x17, 0x1e}, {0xa, 0x11},  {0x18, 0x1f}, {0x19, 0x21},
};

// NON_MATCHING: setKind compares the kind in a register instead of spilling it to the
// stack, so the stack frame is smaller.
void MapMarkerWithLocation::setData(MapMarkerData* data) {
    setKind(data->mKind);
    mIconKind = sMarkerIconKinds[sead::Mathi::clamp(data->mKind, 0, 0x2d)][0];
    mIconType = sMarkerIconKinds[sead::Mathi::clamp(data->mKind, 0, 0x2d)][1];
    setPos(data->mPos);
    mFlags = data->mMessageKey ? (mFlags | 0x800) : (mFlags & ~0x800u);
    mData = data;
}

void MapMarkerWithLocation::resolveFlagHandles() {
    auto* data = mData;
    if (data && data->mFlagName && data->mFlagName[0] != '\0')
        data->mFlagHandle = ksys::gdt::Manager::instance()->getS32Handle(data->mFlagName);
}

void MapMarkerWithLocation::resetState() {
    initFlagStates();
    MapMarker::resetState();
}

void MapMarkerWithLocation::refreshVisibilityOnFlagChange() {
    updateFlagStates();
    MapMarker::refreshVisibilityOnFlagChange();
}

void MapMarkerWithLocation::clearStateFlags() {
    MapMarker::clearStateFlags();
    mFlags &= ~0x10000u;
}

void MapMarkerWithLocation::updateVisibility() {
    if (!mData)
        return;

    mAreaVisibility = mData->mVisibility;
    mFlags = mAreaVisibility > 0 ? (mFlags | 0x8000) : (mFlags & ~0x8000u);
    setVisible((mFlags >> 15) & 1);
    MapMarkerWithLocation::updateVisibilityOnFlagChange();
}

void MapMarkerWithLocation::initFlagStates() {
    mFlags &= ~0x10000u;
    MapMarkerWithLocation::updateVisibility();
}

// NON_MATCHING: the compiler selects the old or updated visibility bit conditionally
// and stores the flags once instead of branching on the change bit after the first store.
void MapMarkerWithLocation::updateFlagStates() {
    if (!mData ||
        !ksys::gdt::Manager::instance()->getParam().get().getBuffer()->hasCopiedS32Flags())
        return;

    const s32 visibility = mData->mVisibility;
    const bool changed = (visibility > 0) != ((mFlags >> 15) & 1);
    mAreaVisibility = visibility;
    mFlags = changed ? (mFlags | 0x10000) : (mFlags & ~0x10000u);
    if (mFlags & 0x10000)
        mFlags = visibility > 0 ? (mFlags | 0x8000) : (mFlags & ~0x8000u);
}

void MapMarkerWithLocation::updateVisibilityOnFlagChange() {
    mFlags = (mFlags & 0x8000) ? (mFlags | 0x80) : (mFlags & ~0x80u);
}

// clang-format off
// NON_MATCHING: same resets as the original, but the default positions are loaded through the
// GOT and the inlined base destructor is scheduled differently.
MapMarkerStartPoint::~MapMarkerStartPoint() {
    mName = sead::SafeString();
    mFlagHandle = ksys::gdt::InvalidHandle;
}

// NON_MATCHING: same resets as the original, but the empty-string reset and the inlined base
// destructors produce a different instruction schedule.
MapMarkerDungeon::~MapMarkerDungeon() {
    mName = sead::SafeString();
    mDungeonNum = -1;
    mOpenFlag = ksys::gdt::InvalidHandle;
    mClearFlag = ksys::gdt::InvalidHandle;
    mTreasureFlag = ksys::gdt::InvalidHandle;
}

// NON_MATCHING: same resets as the original, but the empty-string reset and the inlined base
// destructors produce a different instruction schedule.
MapMarkerHeroDungeon::~MapMarkerHeroDungeon() {
    mName = sead::SafeString();
    mDungeonNum = -1;
    mOpenFlag = ksys::gdt::InvalidHandle;
    mClearFlag = ksys::gdt::InvalidHandle;
    mTreasureFlag = ksys::gdt::InvalidHandle;
}

// NON_MATCHING: same resets as the original, but the base destructors are scheduled differently
// and the proc link reset is written unconditionally (BaseProcLink::reset is already idempotent).
MapMarkerRemains::~MapMarkerRemains() {
    mProcLink.reset();
    mName = sead::SafeString();
    mEnterFlag = ksys::gdt::InvalidHandle;
    mClearFlag = ksys::gdt::InvalidHandle;
    mVisibleWhenCleared = false;
    mUseWarpNamesFromData = true;
}
// clang-format on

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
