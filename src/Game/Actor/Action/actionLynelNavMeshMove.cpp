#include "Game/Actor/Action/actionLynelNavMeshMove.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::action {

LynelNavMeshMove::LynelNavMeshMove(const InitArg& arg) : AnimalMoveGuidedBase(arg) {}

LynelNavMeshMove::~LynelNavMeshMove() = default;

bool LynelNavMeshMove::init_(sead::Heap* heap) {
    return AnimalMoveGuidedBase::init_(heap);
}

void LynelNavMeshMove::enter_(ksys::act::ai::InlineParamPack* params) {
    AnimalMoveGuidedBase::enter_(params);
    mTurnLean.reset(mActor);
}

void LynelNavMeshMove::leave_() {
    mTurnLean.reset(mActor);
    AnimalMoveGuidedBase::leave_();
}

void LynelNavMeshMove::loadParams_() {
    AnimalMoveGuidedBase::loadParams_();
    getDynamicParam(&mTargetPos_d, "TargetPos");
    mTurnLean.loadParams(this);
}

void LynelNavMeshMove::calc_() {
    AnimalMoveGuidedBase::calc_();
    auto* nav = mActor->getNavMeshCharacter();
    if (!nav)
        return;

    auto dir = *mTargetPos_d - mActor->getMtx().getTranslation();
    dir.y = 0.0f;
    const f32 distance = dir.length();
    mTurnLean.update(mActor, nav->getMoveDir(), distance);
}

}  // namespace uking::action
