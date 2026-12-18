#include "Game/Actor/Action/actionStopJump.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

StopJump::StopJump(const InitArg& arg) : StopBase(arg) {}

StopJump::~StopJump() = default;

bool StopJump::init_(sead::Heap* heap) {
    return StopBase::init_(heap);
}

void StopJump::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);
    mState = State::Ground;
}

void StopJump::leave_() {
    StopBase::leave_();
}

void StopJump::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpLoopAS_s, "JumpLoopAS");
    getStaticParam(&mLandingAS_s, "LandingAS");
}

// NON_MATCHING: the compiler forms the address of mLandingAS_s in a separate step instead of as
// part of the memory access to its vtable; the string and animation played are identical.
void StopJump::calc_() {
    StopBase::calc_();

    if (isFinished() || isFailed())
        return;

    switch (mState) {
    case State::Ground:
        if (!uking::act::isBgGroundHit(mActor, false))
            return;

        if (auto* cc = mActor->getCharacterController()) {
            cc->setJumping(true);
            cc->setJumpHeight(*mJumpHeight_s);
        }

        playAS(mJumpLoopAS_s.cstr(), false, 0, 0, -1.0f);
        mState = State::JumpLoop;
        break;

    case State::JumpLoop:
        if (!uking::act::isBgGroundHit(mActor, false) && !uking::ai::willHitGroundThisFrame(mActor))
            return;

        if (!mLandingAS_s.isEmpty()) {
            playAS(mLandingAS_s.cstr(), false, 0, 0, -1.0f);
            mState = State::Landing;
        } else {
            setFinished();
        }
        break;

    case State::Landing:
        if (isFinishedAS(0, 0))
            setFinished();
        break;
    }
}

bool StopJump::isFinished() const {
    if (ksys::act::ai::ActionBase::isFinished())
        return true;

    if (mState != State::JumpLoop || !mLandingAS_s.isEmpty())
        return false;

    return uking::act::isBgGroundHit(mActor, false) || uking::ai::willHitGroundThisFrame(mActor);
}

}  // namespace uking::action
