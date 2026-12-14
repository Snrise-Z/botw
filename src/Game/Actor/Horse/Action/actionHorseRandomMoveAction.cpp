#include "Game/Actor/Horse/Action/actionHorseRandomMoveAction.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

#include <math/seadMathCalcCommon.h>

namespace uking::action {

HorseRandomMoveAction::HorseRandomMoveAction(const InitArg& arg) : AnimalMoveGuidedBase(arg) {}

void HorseRandomMoveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    AnimalMoveGuidedBase::enter_(params);

    auto* rideable = mActor->getRideableUnchecked();
    const sead::Vector3f* target_pos =
        rideable == nullptr ? &sead::Vector3f::zero : &rideable->mMoveTargetPos;

    if (auto* nav_mesh = mActor->getNavMeshCharacter()) {
        if (*mIsCancelRequestedPathFirst_s)
            nav_mesh->resetSearchResult();
    }

    if (!uking::act::setRandomNavMeshMoveTargets(
            sead::Mathf::deg2rad(*mDirRangeDegree_s), *mRadiusLimit_s, *mDirRandomValue_s,
            *mForwardDirDistCoefficient_s, *mRejectDistRatioByNavMeshQuery_s, mActor, target_pos))
        setFailed();
}

void HorseRandomMoveAction::loadParams_() {
    AnimalMoveGuidedBase::loadParams_();
    getStaticParam(&mRadiusLimit_s, "RadiusLimit");
    getStaticParam(&mForwardDirDistCoefficient_s, "ForwardDirDistCoefficient");
    getStaticParam(&mDirRandomValue_s, "DirRandomValue");
    getStaticParam(&mDirRangeDegree_s, "DirRangeDegree");
    getStaticParam(&mRejectDistRatioByNavMeshQuery_s, "RejectDistRatioByNavMeshQuery");
    getStaticParam(&mIsCancelRequestedPathFirst_s, "IsCancelRequestedPathFirst");
}

}  // namespace uking::action
