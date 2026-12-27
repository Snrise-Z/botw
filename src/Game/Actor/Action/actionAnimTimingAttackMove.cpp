#include "Game/Actor/Action/actionAnimTimingAttackMove.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::action {

AnimTimingAttackMove::AnimTimingAttackMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AnimTimingAttackMove::~AnimTimingAttackMove() = default;

bool AnimTimingAttackMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AnimTimingAttackMove::enter_(ksys::act::ai::InlineParamPack*) {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    act::addAtkBodyToWorldByName(mActor, mRigidBodyName_s, nullptr);

    mNextMoveBackwards = false;
    mCanUseNavMesh = false;
    mCanUseNavMeshOnEnter = false;
    if (auto* nav = mActor->getNavMeshCharacter()) {
        mCanUseNavMesh = (nav->getNavMeshInfo() & 0xffff) != 0x17;
        mCanUseNavMeshOnEnter = mCanUseNavMesh;
    }
}

void AnimTimingAttackMove::leave_() {
    act::removeAtkBodyFromWorldByName(mActor, mRigidBodyName_s);
}

void AnimTimingAttackMove::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mIsRound_s, "IsRound");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void AnimTimingAttackMove::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
