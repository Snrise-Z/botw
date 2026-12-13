#include "Game/UI/uiMapMarkerGuardian.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadScopedLock.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiMapAppDataMgr.h"
#include "Game/UI/uiMapMarkerPlayer.h"
#include "Game/UI/uiScreenAppMap.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Ecosystem/ecoSystem.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/ui2dAnimTransform.h"

namespace uking::ui {

const u8 MapAppDataMgr::sIconKindVisibleByArea[29][26] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

// NON_MATCHING: same resets, but the inlined MapMarker destructor copies the default marker
// positions element-wise and schedules the field resets differently.
MapMarkerGuardian::~MapMarkerGuardian() {
    if (mLink.hasProc())
        mLink.reset();
}

void MapMarkerGuardian::resetState() {
    mFlags &= ~0x777fu;
    updateVisibility();
    updatePos();
    mGuardianState = 0;
    mPrevGuardianState = 0;
}

void MapMarkerGuardian::refreshVisibilityOnFlagChange() {
    updateVisibilityOnFlagChange();
    MapMarker::calcVisible();
}

void MapMarkerGuardian::refreshPos() {
    updateFocus();
}

void MapMarkerGuardian::refreshPosOnMap() {
    updatePosOnMap();
    updateFocusOnMap();
}

void MapMarkerGuardian::updateVisibility() {
    setVisible(false);
}

void MapMarkerGuardian::updatePos() {}

void MapMarkerGuardian::applyFlag200State() {
    if (!(mFlags & 1))
        return;

    setFlag200AndQueueChange(false);
}

void MapMarkerGuardian::setVisibleFlag(bool visible) {
    if (visible == static_cast<bool>((mFlags >> 4) & 1))
        mFlags &= ~0x20u;
    else
        mFlags |= 0x20;

    if (!visible)
        mFlags &= ~0x10u;
    else
        mFlags |= 0x10;
}

void MapMarkerGuardian::setFocusedFlag(bool focused) {
    if (focused == static_cast<bool>(mFlags & 1))
        mFlags &= ~0x2u;
    else
        mFlags |= 0x2;

    if (!focused)
        mFlags &= ~0x1u;
    else
        mFlags |= 0x1;

    mFlags |= (mFlags & 0x2) << 13;
}

bool MapMarkerGuardian::isGuardianStateSet() const {
    return static_cast<u32>(mGuardianState - 1) < 2;
}

void MapMarkerGuardian::refreshActorLink() {
    mPrevHasActor = mHasActor;

    if (mObject && !mLink.hasProc()) {
        ksys::act::Actor* actor = mObject->tryGetActor(false);
        if (actor) {
            if (mLink.hasProc())
                mLink.reset();
            mLink.acquire(actor, false);
        } else if (mLink.hasProc()) {
            mLink.reset();
        }
    }

    mHasActor = mLink.hasProc();
}

// NON_MATCHING: same logic, but the compiler reloads the manager instance and allocates
// registers differently.
void MapMarkerGuardian::setFocused(bool focused) {
    setFocusedFlag(focused);

    if ((mFlags & 0x3) != 0x3)
        return;

    if (auto* node = MapAppDataMgr::instance()->findActorIconFocusNodeMaybe(this))
        MapAppDataMgr::instance()->removeActorIconFocusNodeMaybe(node);

    MapAppDataMgr::instance()->addActorIconFocusNode(this);
}

// NON_MATCHING: same logic, but the compiler duplicates the list push code for the found and
// not-found paths and allocates registers differently.
void MapMarkerGuardian::setVisible(bool visible) {
    setVisibleFlag(visible);

    const auto lock = sead::makeScopedLock(MapAppDataMgr::instance()->mCriticalSection);

    if ((mFlags & 0x30) == 0x30) {
        if (auto* node = MapAppDataMgr::instance()->findActorIcon(this))
            MapAppDataMgr::instance()->mVisibleActorIcons.erase(node);
        MapAppDataMgr::instance()->mVisibleActorIcons.emplaceBack(this);
    } else if ((mFlags & 0x31) == 0x20) {
        if (auto* node = MapAppDataMgr::instance()->findActorIcon(this))
            MapAppDataMgr::instance()->mVisibleActorIcons.erase(node);
    }
}

// NON_MATCHING: same logic, but the compiler duplicates the list push code for the found and
// not-found paths and allocates registers differently.
s32 MapMarkerGuardian::setVisibleAndTrack(bool visible) {
    setVisibleFlag(visible);

    const auto lock = sead::makeScopedLock(MapAppDataMgr::instance()->mCriticalSection);

    if ((mFlags & 0x30) == 0x30) {
        if (auto* node = MapAppDataMgr::instance()->findActorIcon(this))
            MapAppDataMgr::instance()->mVisibleActorIcons.erase(node);
        MapAppDataMgr::instance()->mVisibleActorIcons.emplaceBack(this);
        return 1;
    }

    if ((mFlags & 0x31) == 0x20) {
        if (auto* node = MapAppDataMgr::instance()->findActorIcon(this)) {
            MapAppDataMgr::instance()->mVisibleActorIcons.erase(node);
            return -1;
        }
    }

    return 0;
}

// NON_MATCHING: same logic, but the compiler lays out the shared hide tail and allocates the
// manager/player pointers differently.
s32 MapMarkerGuardian::updateVisibilityByTowerArea() {
    if (!mObject)
        return setVisibleAndTrack(false);

    if (Manager::instance()->mMapAppStateFlags & 0x40)
        return 0;

    if (MapAppDataMgr::instance()->mMapMode == 2)
        return setVisibleAndTrack(true);

    MapMarkerPlayer* player = MapAppDataMgr::instance()->mPlayerIcon;
    if (!player)
        return setVisibleAndTrack(false);

    if (player->mAreaId == -1)
        return setVisibleAndTrack(false);

    if (player->mMapAreaNum != 0xff &&
        !(MapAppDataMgr::instance()->mTowerMask & (1 << player->mAreaId)))
        return setVisibleAndTrack(false);

    if (!mLink.hasProc()) {
        if (mAreaId == -1)
            return setVisibleAndTrack(false);

        const s32 area = MapAppDataMgr::instance()->mPlayerIcon ?
                             MapAppDataMgr::instance()->mPlayerIcon->mAreaId :
                             0;
        if (mAreaId != area)
            return setVisibleAndTrack(false);

        if (!mObject)
            return 0;
    }

    return setVisibleAndTrack(true);
}

// NON_MATCHING: same logic, but the compiler lays out the shared hide tail differently.
void MapMarkerGuardian::updateVisibilityOnFlagChange() {
    if (!mObject) {
        setVisible(false);
        return;
    }

    if (Manager::instance()->mMapAppStateFlags & 0x40)
        return;

    if (MapAppDataMgr::instance()->mMapMode == 2) {
        setVisible(true);
        return;
    }

    MapMarkerPlayer* player = MapAppDataMgr::instance()->mPlayerIcon;
    if (!player) {
        setVisible(false);
        return;
    }

    if (player->mAreaId == -1) {
        setVisible(false);
        return;
    }

    if (player->mMapAreaNum != 0xff &&
        !(MapAppDataMgr::instance()->mTowerMask & (1 << player->mAreaId))) {
        setVisible(false);
        return;
    }

    if (mLink.hasProc()) {
        setVisibleAndTrack(true);
        return;
    }

    if (mAreaId == -1) {
        setVisibleAndTrack(false);
        return;
    }

    const s32 area = MapAppDataMgr::instance()->mPlayerIcon ?
                         MapAppDataMgr::instance()->mPlayerIcon->mAreaId :
                         0;
    if (mAreaId != area) {
        setVisibleAndTrack(false);
        return;
    }

    if (!mObject)
        return;

    setVisibleAndTrack(true);
}

// NON_MATCHING: same logic, but the compiler copies the actor matrix translation and schedules
// the stores differently.
void MapMarkerGuardian::updatePosOnMap() {
    auto* ui_mgr = Manager::instance();
    if (ui_mgr->mState != 5 || (ui_mgr->mMapAppStateFlags & 0x20))
        return;

    sead::Vector3f pos = sead::Vector3f::zero;
    if (!mLink.hasProc()) {
        if (mObject)
            pos = mObject->getTranslate();
    } else {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLink, &accessor);

        const sead::Matrix34f& mtx = accessor.getActorMtx();
        pos.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
        mWorldPos = pos;
    }

    setPos(pos);
}

// NON_MATCHING: same logic, but the compiler evaluates the two Guardian state conditions in the
// opposite order.
void MapMarkerGuardian::updateActorState() {
    auto* ui_mgr = Manager::instance();
    if (ui_mgr->mState != 5 || (ui_mgr->mMapAppStateFlags & 0x20))
        return;

    mPrevGuardianState = mGuardianState;

    if (!mLink.hasProc()) {
        mGuardianState = 0;
        return;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mLink, &accessor) &&
        uking::act::getGuardianFromAccessorMaybe(accessor) != nullptr) {
        const s32 state = uking::act::getGuardianStateFromAccessor(accessor);
        if (state == 5)
            mGuardianState = 2;
        else if (state == 6 || state == 7)
            mGuardianState = 1;
        else
            mGuardianState = 0;
    }
}

// NON_MATCHING: same logic, but the compiler orders the area/state checks and the animation
// scale block differently.
void MapMarkerGuardian::updateFocusOnMap() {
    auto* mgr = MapAppDataMgr::instance();

    if (mgr->mMapMode == 1)
        setFocused((mFlags >> 4) & 1);
    else if (mgr->mMapMode == 2)
        setFocused(true);
    else if (MapAppDataMgr::sIconKindVisibleByArea[mgr->mCurrentMapArea][mIconKind] == 0 ||
             mgr->mMapAreaChangeTimer >= 0)
        setFocused(false);

    bool area_matches = false;
    if (!mLink.hasProc()) {
        if (mAreaId != -1) {
            const s32 area = mgr->mPlayerIcon ? mgr->mPlayerIcon->mAreaId : 0;
            if (mAreaId == area)
                area_matches = true;
        }
    } else {
        const s32 area =
            ksys::eco::Ecosystem::instance()->getFieldMapArea(mWorldPos.x, mWorldPos.z);
        const s32 player_area = mgr->mPlayerIcon ? mgr->mPlayerIcon->mAreaId : 0;
        if (area == player_area)
            area_matches = true;
    }

    bool focus_by_state = false;
    if (area_matches) {
        if (mgr->mMapScrollEnabled != 0) {
            const auto& min = mgr->mMapBounds.getMin();
            const auto& max = mgr->mMapBounds.getMax();
            if (min.x <= mPos.x && mPos.x <= max.x && min.y <= mPos.z && mPos.z <= max.y)
                focus_by_state = true;
        } else {
            auto* screen = eui::ScreenMgr::instance()->getScreen(0x2a);
            auto* app_map = sead::DynamicCast<ScreenAppMap>(screen);
            if (!(app_map && !app_map->isPosWithinMapRadius(mPos)))
                focus_by_state = true;
        }
    }

    if (focus_by_state && mLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLink, &accessor);
        setFocused(accessor.isStateCalc());
    } else {
        setFocused(false);
    }

    auto* anim = mParent;
    if ((mFlags & 1) == 0) {
        if (anim && mScale >= 0.0f && anim->mFrame != mScale && anim->mFrame == 0.0f)
            mFlags |= 0x4;
    } else if (anim) {
        if (anim->mEnabled & 1) {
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

    if ((~mFlags & 0x60u) == 0)
        mFlags &= ~0x40u;
    if ((~mFlags & 0x42u) == 0)
        mFlags &= ~0x40u;

    if ((mFlags & 0x10) == 0 && ((mFlags & 0x41) == 0x40 || (mFlags & 5) == 4)) {
        const auto lock = sead::makeScopedLock(mgr->mCriticalSection);
        if (auto* node = mgr->findActorIcon(this))
            mgr->mVisibleActorIcons.erase(node);
    }
}

// NON_MATCHING: same logic, but the compiler orders the area/state checks and the animation
// scale block differently.
s32 MapMarkerGuardian::updateOnMap() {
    auto* mgr = MapAppDataMgr::instance();

    if (mgr->mMapMode == 1)
        setFocused((mFlags >> 4) & 1);
    else if (mgr->mMapMode == 2)
        setFocused(true);
    else if (MapAppDataMgr::sIconKindVisibleByArea[mgr->mCurrentMapArea][mIconKind] == 0 ||
             mgr->mMapAreaChangeTimer >= 0)
        setFocused(false);

    bool area_matches = false;
    if (!mLink.hasProc()) {
        if (mAreaId != -1) {
            const s32 area = mgr->mPlayerIcon ? mgr->mPlayerIcon->mAreaId : 0;
            if (mAreaId == area)
                area_matches = true;
        }
    } else {
        const s32 area =
            ksys::eco::Ecosystem::instance()->getFieldMapArea(mWorldPos.x, mWorldPos.z);
        const s32 player_area = mgr->mPlayerIcon ? mgr->mPlayerIcon->mAreaId : 0;
        if (area == player_area)
            area_matches = true;
    }

    bool focus_by_state = false;
    if (area_matches) {
        if (mgr->mMapScrollEnabled != 0) {
            const auto& min = mgr->mMapBounds.getMin();
            const auto& max = mgr->mMapBounds.getMax();
            if (min.x <= mPos.x && mPos.x <= max.x && min.y <= mPos.z && mPos.z <= max.y)
                focus_by_state = true;
        } else {
            auto* screen = eui::ScreenMgr::instance()->getScreen(0x2a);
            auto* app_map = sead::DynamicCast<ScreenAppMap>(screen);
            if (!(app_map && !app_map->isPosWithinMapRadius(mPos)))
                focus_by_state = true;
        }
    }

    if (focus_by_state && mLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLink, &accessor);
        setFocused(accessor.isStateCalc());
    } else {
        setFocused(false);
    }

    auto* anim = mParent;
    if ((mFlags & 1) == 0) {
        if (anim && mScale >= 0.0f && anim->mFrame != mScale && anim->mFrame == 0.0f)
            mFlags |= 0x4;
    } else if (anim) {
        if (anim->mEnabled & 1) {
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

    if ((~mFlags & 0x60u) == 0)
        mFlags &= ~0x40u;
    if ((~mFlags & 0x42u) == 0)
        mFlags &= ~0x40u;

    if ((mFlags & 0x10) != 0 || ((mFlags & 0x41) != 0x40 && (mFlags & 5) != 4))
        return 0;

    const auto lock = sead::makeScopedLock(mgr->mCriticalSection);
    if (auto* node = mgr->findActorIcon(this)) {
        mgr->mVisibleActorIcons.erase(node);
        return -1;
    }
    return 0;
}

}  // namespace uking::ui
