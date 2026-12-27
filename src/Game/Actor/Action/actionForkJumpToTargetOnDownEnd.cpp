#include "Game/Actor/Action/actionForkJumpToTargetOnDownEnd.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

// NON_MATCHING: This build keeps the address of mJumpSpeed in a second saved register across
// the parameter clear, then copies it into the argument register for the VFRValue constructor.
ForkJumpToTargetOnDownEnd::ForkJumpToTargetOnDownEnd(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkJumpToTargetOnDownEnd::~ForkJumpToTargetOnDownEnd() = default;

bool ForkJumpToTargetOnDownEnd::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: This build spills fewer position components and emits separate final Z additions
// for the doubled jump and the target-relative jump instead of sharing their last addition.
void ForkJumpToTargetOnDownEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    const auto pos = mActor->getMtx().getTranslation();
    mJumpDir = *mTargetPos_d;
    mJumpDir -= pos;
    mJumpDir.y = 0.0f;
    const f32 distance = mJumpDir.normalize();

    sead::Vector3f target;
    if (*mIsBasisByTarget_s) {
        if (distance + *mJumpDist_s < *mJumpMinDist_s) {
            target = pos + mJumpDir * *mJumpMinDist_s;
        } else {
            target = *mTargetPos_d + mJumpDir * *mJumpDist_s;
            target.y = pos.y;
        }
    } else {
        target = pos + mJumpDir * *mJumpDist_s * 2.0f;
    }

    if (*mOnGround_s) {
        f32 height;
        if (*mIsBasisByTarget_s)
            act::raycastBgAlongDirMaybe(50.0f, &target, target, -sead::Vector3f::ey);
        else if (act::getTerrainHeight(&height, target))
            target.y = height;
        else
            act::raycastBgAlongDirMaybe(25.0f, &target, target, -sead::Vector3f::ey);
    }

    if (auto* cc = mActor->getCharacterController()) {
        f32 speed = 0.0f;
        f32 time = 0.0f;
        sead::Vector3f gravity;
        act::getActorGravity(&gravity, mActor);
        gravity *= 0.0011111111f;
        act::calcJumpSpeedAndTimeForHeight(*mJumpHeight_s, &speed, &time, &pos, &target, &gravity);
        mJumpSpeed.value = mJumpSpeed.prev_value = speed;
        cc->setSpeedScale(1.0f);
        cc->setSpeed(speed);

        if (!sead::Mathf::equalsEpsilon(*mAngleDir_s, 0.0f)) {
            sead::Matrix33f rotation;
            rotation.makeR({0.0f, *mAngleDir_s, 0.0f});
            mJumpDir = rotation * mJumpDir;
        }
        act::setCharacterControllerFrontDir(cc, mJumpDir);
        cc->setJumpHeight(*mJumpHeight_s);
        cc->setJumping(true);
    }
    mFirstFrame = true;
    mWasAboveEndSpeed = false;
}

void ForkJumpToTargetOnDownEnd::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkJumpToTargetOnDownEnd::loadParams_() {
    getStaticParam(&mAngleDir_s, "AngleDir");
    getStaticParam(&mJumpDist_s, "JumpDist");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mLimitSpeed_s, "LimitSpeed");
    getStaticParam(&mEndGrSpeed_s, "EndGrSpeed");
    getStaticParam(&mJumpMinDist_s, "JumpMinDist");
    getStaticParam(&mOnGround_s, "OnGround");
    getStaticParam(&mIsBasisByTarget_s, "IsBasisByTarget");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ForkJumpToTargetOnDownEnd::calc_() {
    if (mFirstFrame) {
        mFirstFrame = false;
        return;
    }

    auto* actor = mActor;
    if (auto* cc = actor->getCharacterController()) {
        cc->setSpeed(mJumpSpeed.value * 30.0f);
        act::setCharacterControllerFrontDir(cc, mJumpDir);
    }

    if (actor->getVelocity().y > *mEndGrSpeed_s)
        mWasAboveEndSpeed = true;
    if ((mWasAboveEndSpeed && actor->getVelocity().y <= *mEndGrSpeed_s) ||
        act::isBgGroundHit(actor, false)) {
        setFinished();
    }
}

}  // namespace uking::action
