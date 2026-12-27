#include "Game/UI/uiMapMarkerMotorcycle.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actMotorcycleMgr.h"

namespace uking::ui {

void MapMarkerMotorcycle::updateVisibility() {
    auto* mgr = MotorcycleMgr::instance();
    auto* player = act::PlayerInfo::instance()->getPlayer_();
    if (!mgr || !player || mgr->checkIsActorRidingMotorcycle(player))
        setVisible(false);
    else
        setVisible(mgr->hasMotorcycle());
}

void MapMarkerMotorcycle::updateVisibilityOnFlagChange() {
    MapMarkerMotorcycle::updateVisibility();
}

void MapMarkerMotorcycle::updatePos() {
    if (!(mFlags & 0x10))
        return;

    if (auto* mgr = MotorcycleMgr::instance()) {
        sead::Vector3f pos{0.0f, 0.0f, 0.0f};
        if (mgr->getMotorcyclePos(&pos))
            setPos(pos);
    }
}

void MapMarkerMotorcycle::updatePosOnMap() {
    MapMarkerMotorcycle::updatePos();
}

}  // namespace uking::ui
