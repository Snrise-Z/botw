#include "Game/Actor/Horse/Action/actionHorseMoveToTargetAction.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::action {

HorseMoveToTargetAction::HorseMoveToTargetAction(const InitArg& arg) : AnimalMoveGuidedBase(arg) {}

bool HorseMoveToTargetAction::init_(sead::Heap* heap) {
    return AnimalMoveGuidedBase::init_(heap);
}

void HorseMoveToTargetAction::enter_(ksys::act::ai::InlineParamPack* params) {
    AnimalMoveGuidedBase::enter_(params);

    // Entry queries the same three components as guided movement, but only requires the nav mesh.
    mActor->getRideableUnchecked();
    mActor->getCharacterController();
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return;

    if (*mIsCancelRequestedPathFirst_s)
        nav_mesh->resetSearchResult();
    if (mTargetPos_d && !mTargetPos_d->isNan()) {
        nav_mesh->setGoalPos(*mTargetPos_d);
        nav_mesh->resetSearchPositions();
    }
}

void HorseMoveToTargetAction::leave_() {
    AnimalMoveGuidedBase::leave_();
}

void HorseMoveToTargetAction::loadParams_() {
    AnimalMoveGuidedBase::loadParams_();
    getStaticParam(&mIsCancelRequestedPathFirst_s, "IsCancelRequestedPathFirst");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void HorseMoveToTargetAction::calc_() {
    AnimalMoveGuidedBase::calc_();
}

}  // namespace uking::action
