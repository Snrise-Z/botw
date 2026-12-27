#include "Game/Actor/Action/actionForkASTrgStepMove.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

// NON_MATCHING: two parameter pairs are cleared earlier, before the vtable store.
ForkASTrgStepMove::ForkASTrgStepMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkASTrgStepMove::~ForkASTrgStepMove() = default;

bool ForkASTrgStepMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkASTrgStepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mStepDir = mActor->getVelocity();
    mStepDir.y = 0.0f;
    mMoveSpeed.value = mMoveSpeed.prev_value = mStepDir.normalize();
    mStepTimer = -1.0f;
    act::getActorRotationMatrix(&mRotationMtx, mActor);
}

void ForkASTrgStepMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkASTrgStepMove::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCloseDist_s, "CloseDist");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ForkASTrgStepMove::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
