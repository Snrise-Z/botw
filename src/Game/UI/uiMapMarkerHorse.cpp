#include "Game/UI/uiMapMarkerHorse.h"

#include <math/seadVector.h>
#include "Game/Actor/Horse/actHorseMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "Game/UI/uiScreenAppMap.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::ui {

s32 MapMarkerHorse::getKind() {
    return 2;
}

void MapMarkerHorse::updateVisibility() {
    if (auto* player = act::PlayerInfo::instance()->getPlayer())
        mIsHorseActive = player->isRidingHorse();

    setVisible(!mIsHorseActive && ksys::gdt::getFlag_Horse_ActiveIndex(false) != -1);
}

void MapMarkerHorse::updatePos() {
    sead::Vector3f pos(0.0f, 0.0f, 0.0f);
    ksys::gdt::getFlag_Horse_Pos_For_Map(&pos, false);
    setPos(pos);
}

void MapMarkerHorse::updateVisibilityOnFlagChange() {
    bool active = false;
    if (auto* player = act::PlayerInfo::instance()->getPlayer_()) {
        if (auto* ride_info = player->getRideInfo()) {
            if ((ride_info->mRideState & 0x3) == 0x3 && ride_info->mRiddenActorLink.hasProc()) {
                if (auto* horse_mgr = act::HorseMgr::instance())
                    active = horse_mgr->isActiveHorseLink(ride_info->mRiddenActorLink);
            }
        }
    }

    if (active != mIsHorseActive) {
        setVisible(!active && ksys::gdt::getFlag_Horse_ActiveIndex(false) != -1);
    } else if (!active) {
        const bool visible = ksys::gdt::getFlag_Horse_ActiveIndex(false) != -1;
        if (visible != static_cast<bool>((mFlags >> 4) & 1))
            setVisible(visible);
    }

    mIsHorseActive = active;
}

void MapMarkerHorse::updatePosOnMap() {
    sead::Vector3f pos(0.0f, 0.0f, 0.0f);
    ksys::gdt::getFlag_Horse_Pos_For_Map(&pos, false);
    setPos(pos);
}

// NON_MATCHING: same logic, but the compiler merges the two setFocused(true) call sites and their
// vtable loads into one shared tail, whereas the original loads the vtable in each branch.
void MapMarkerHorse::updateFocusInMapRadius() {
    bool horse_icon_enabled = false;
    if (auto* horse_mgr = act::HorseMgr::instance()) {
        if (horse_mgr->getOwnedHorseLink().hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&horse_mgr->getOwnedHorseLink(), &accessor);
            horse_icon_enabled = act::isHorseMapIconEnabled(accessor);
        }
    }

    if (horse_icon_enabled) {
        setFocused(true);
    } else {
        auto* screen = eui::ScreenMgr::instance()->getScreen(0x2a);
        auto* app_map = sead::DynamicCast<ScreenAppMap>(screen);
        if (app_map && app_map->isPosWithinMapRadius(mPos))
            setFocused(true);
        else
            setFocused(false);
    }
}

}  // namespace uking::ui
