#include "Game/Actor/AI/aiWolfLinkShiekSensorRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/RadarMgr.h"
#include "Game/UI/uiMapAppDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

WolfLinkShiekSensorRoot::WolfLinkShiekSensorRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WolfLinkShiekSensorRoot::~WolfLinkShiekSensorRoot() = default;

bool WolfLinkShiekSensorRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WolfLinkShiekSensorRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    uking::ui::showRuntimeTip(0xe);
    changeChild("誘導", params);
}

void WolfLinkShiekSensorRoot::calc_() {
    auto* map_app_data_mgr = uking::ui::MapAppDataMgr::instance();
    auto* radar_mgr = uking::RadarMgr::instance();

    // Fail while the Sheikah Sensor is not searching, has no target or just changed its target;
    // the root AI then restarts this action.
    if (!map_app_data_mgr->isSheikSensorSearchEnabled() ||
        !uking::ui::isSheikSensorTargetSet(map_app_data_mgr) || radar_mgr->isTargetChanged()) {
        setFailed();
        return;
    }

    if (*mUpdateTarget_d) {
        auto* navmesh = mActor->getNavMeshCharacter();
        navmesh->mCS.lock();
        sead::Vector3f goal = navmesh->mSearchGoalPos;
        navmesh->mCS.unlock();

        if (!goal.isNan()) {
            const sead::Vector3f search_pos = radar_mgr->getSearchPos();
            const f32 dx = goal.x - search_pos.x;
            const f32 dz = goal.z - search_pos.z;
            const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz);
            if (distance > mDistanceUntilUpdateTargetSq) {
                auto* child = getCurrentChild();
                ksys::act::ai::InlineParamPack params;
                params.addActor(uking::act::PlayerInfo::getSomeProcLink(), "LeaderActor", -1);
                params.addVec3(search_pos, "TargetPos", -1);
                child->setFailed();
                changeChild("誘導", &params);
            }
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        // The sensor target is gone, so this action is done.
        if (child->isFinished()) {
            if (!uking::ui::isSheikSensorTargetSet(map_app_data_mgr))
                setFinished();
        } else {
            setFailed();
        }
    }
}

void WolfLinkShiekSensorRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WolfLinkShiekSensorRoot::loadParams_() {
    if (getStaticParam(&mDistanceUntilUpdateTarget_s, "DistanceUntilUpdateTarget")) {
        const f32 distance = *mDistanceUntilUpdateTarget_s;
        mDistanceUntilUpdateTargetSq = distance * distance;
    }
    getDynamicParam(&mUpdateTarget_d, "UpdateTarget");
}

}  // namespace uking::ai
