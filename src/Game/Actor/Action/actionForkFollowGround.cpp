#include "Game/Actor/Action/actionForkFollowGround.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

namespace {

sead::Vector3f getUpDir(const ksys::phys::CharacterController* cc) {
    auto up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

}  // namespace

// NON_MATCHING: the compiler clears the timer and rotation speed before the five parameter
// pointers and pairs the pointer stores starting at the second pointer instead of the first.
ForkFollowGround::ForkFollowGround(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkFollowGround::~ForkFollowGround() = default;

bool ForkFollowGround::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkFollowGround::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    if (!cc->getGroundNormalMaybe(&mTargetUpDir))
        mTargetUpDir = getUpDir(cc);

    mActor->getMtx().getTranslation(mLastPos);
    if (*mUpdateFrameCountAfterNoMove_s < 0)
        mUpdateTimer.reset(1.0f, 0.0f);
    else
        mUpdateTimer.reset(*mUpdateFrameCountAfterNoMove_s);

    act::getActorRotationMatrix2(&mRotationMtx, mActor);
    const f32 speed = mActor->getAngVelocity().length();
    mRotSpd = speed > *mRotSpd_s ? *mRotSpd_s : speed;
    mFlags.set(Flag::Changeable);
}

void ForkFollowGround::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkFollowGround::loadParams_() {
    getStaticParam(&mUpdateFrameCountAfterNoMove_s, "UpdateFrameCountAfterNoMove");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mUpdateTargetUpDirMinAngle_s, "UpdateTargetUpDirMinAngle");
    getStaticParam(&mUpdateTargetUpDirRatio_s, "UpdateTargetUpDirRatio");
}

void ForkFollowGround::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
