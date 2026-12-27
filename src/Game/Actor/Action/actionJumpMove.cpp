#include "Game/Actor/Action/actionJumpMove.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

JumpMove::JumpMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

JumpMove::~JumpMove() = default;

bool JumpMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the unrolled ray tests keep the start coordinates in integer registers before
// moving them to float registers for the endpoints. The stack layout and stores also differ.
void JumpMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    mPreJumpTimer.reset(*mPreJumpWait_s);
    mLandingPos = mActor->getMtx().getTranslation();
    const auto front = cc->mVelocity;
    const f32 angle_limit = *mRandAngleLimit_s;
    const auto pick_direction = [](sead::Vector3f dir, f32 limit) {
        const f32 angle = sead::GlobalRandom::instance()->getF32Range(-limit, limit);
        sead::Matrix33f rotation;
        rotation.makeR({0.0f, angle, 0.0f});
        dir.rotate(rotation);
        return dir;
    };

    // Try two forward paths before turning back with a wider spread.
    bool blocked = true;
    for (s32 i = 0; i < 2; ++i) {
        const auto dir = pick_direction(front, angle_limit);
        sead::Vector3f start;
        mActor->getMtx().getTranslation(start);
        const auto end = start + dir * 5.0f;
        if (!act::rayCastSimple(start, end, nullptr, nullptr, nullptr, 0.5f)) {
            const auto above = end + sead::Vector3f(0.0f, 5.0f, 0.0f);
            act::raycastBgAlongDirMaybe(10.0f, &mLandingPos, above, -sead::Vector3f::ey);
            blocked = false;
            break;
        }
    }
    if (blocked) {
        const auto dir = pick_direction(-front, angle_limit * 2.0f);
        mLandingPos = mActor->getMtx().getTranslation() + dir * 5.0f;
    }

    const f32 height = *mJumpHeight_s;
    mJumpHeight = sead::GlobalRandom::instance()->getF32Range(height, height * 1.5f);
    mGroundedFramesAfterJump = 0;
    mJumpRequested = false;
    mWaitingForLanding = false;
    mLanded = false;

    mJumpDir = mLandingPos - mActor->getMtx().getTranslation();
    mJumpDir.y = 0.0f;
    mJumpDir.normalize();
    if (mJumpDir.x == 0.0f && mJumpDir.z == 0.0f) {
        mJumpDir = cc->mVelocity;
        mJumpHeight = 0.0f;
        setFailed();
        return;
    }

    const f32 min_speed = *mMinMoveSpeed_s;
    const f32 max_speed = *mMaxMoveSpeed_s;
    mMoveSpeed = sead::GlobalRandom::instance()->getF32Range(min_speed, max_speed) * 30.0f;
    cc->setSpeed(0.0f);
    if (!mASKey_s.isEmpty())
        playAS(mASKey_s.cstr(), false, 0, 0, -1.0f);
}

void JumpMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void JumpMove::loadParams_() {
    getStaticParam(&mPreJumpWait_s, "PreJumpWait");
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mMinMoveSpeed_s, "MinMoveSpeed");
    getStaticParam(&mRandAngleLimit_s, "RandAngleLimit");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mASKey_s, "ASKey");
}

// NON_MATCHING: the original checks the landing-wait flag again before advancing the grounded
// counter. The preceding grounded and landing branches already establish that it is clear.
void JumpMove::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    const bool grounded = cc->isOnGround();
    if (mWaitingForLanding && grounded) {
        mLanded = true;
    } else if (!grounded) {
        mWaitingForLanding = true;
    } else if (mJumpRequested && mGroundedFramesAfterJump++ >= 5) {
        // Treat a jump that never took off as landing on the next grounded frame.
        mJumpRequested = false;
        mWaitingForLanding = true;
    }

    mPreJumpTimer.update();
    if (mPreJumpTimer.hasEnded(0.0f) && mJumpHeight > 0.0f) {
        cc->setSpeed(mMoveSpeed);
        cc->setJumpHeight(mJumpHeight);
        cc->setJumping(true);
        mGroundedFramesAfterJump = 0;
        mJumpRequested = true;
    }

    auto dir = cc->mVelocity;
    sead::Vector2f from(dir.x, dir.z);
    sead::Vector2f to(mJumpDir.x, mJumpDir.z);
    from.normalize();
    to.normalize();
    const f32 dot = dir.dot(mJumpDir);
    const f32 angle = sead::Mathf::atan2(dir.cross(mJumpDir).length(), dot);
    const f32 step = sead::Mathf::deg2rad(15.0f);
    if (angle > step) {
        sead::Matrix33f rotation;
        rotation.makeR({0.0f, to.cross(from) >= 0.0f ? step : -step, 0.0f});
        dir.rotate(rotation);
    } else {
        dir = mJumpDir;
        dir.normalize();
    }
    act::setCharacterControllerFrontDir(cc, dir);
    cc->updateVelocity(dir);
}

bool JumpMove::isFinished() const {
    return mLanded;
}

}  // namespace uking::action
