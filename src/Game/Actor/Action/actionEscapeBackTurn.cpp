#include "Game/Actor/Action/actionEscapeBackTurn.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

namespace {

/// Returns the direction opposite to the controller's gravity, i.e. "up".
sead::Vector3f getUpDir(const ksys::phys::CharacterController* cc) {
    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

}  // namespace

EscapeBackTurn::EscapeBackTurn(const InitArg& arg) : ActionEx(arg) {}

EscapeBackTurn::~EscapeBackTurn() = default;

void EscapeBackTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS("BackTurn", false, 0, 0, -1.0f);
    mState = 0;
    initTurnDirAndSpeed();
}

void EscapeBackTurn::leave_() {
    if (auto* cc = mActor->getCharacterController())
        cc->setAngularVelocity(sead::Vector3f::zero);
}

void EscapeBackTurn::loadParams_() {
    if (!mActor->getParam())
        return;

    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTurnDir_d, "TurnDir");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
}

void EscapeBackTurn::initTurnDirAndSpeed() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    const sead::Vector3f up = getUpDir(cc);

    sead::Vector3f dir = mActor->getVelocity();
    ksys::util::projectOnPlane(&dir, dir, up);
    const f32 speed = dir.normalize();
    mSpeedVFR.value = mSpeedVFR.prev_value = speed;
    uking::act::setCharacterControllerFrontDir(cc, dir);
}

// NON_MATCHING: pure codegen difference. The target position is copied to the stack with its x and
// y components loaded before z in the original and after z here (and the matching stores in the
// reverse order); the values, the projections and every call are identical.
void EscapeBackTurn::turnTowardsTarget(const sead::Vector3f& up) {
    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

    sead::Vector3f dir = *mTargetPos_d;
    dir -= mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    sead::Vector3f front_dir;
    mActor->getMtx().getBase(front_dir, 2);
    ksys::util::projectOnPlane(&front_dir, front_dir, up);
    front_dir.normalize();

    uking::act::rotateMatrixTowardsDir(&mRotationMtx, front_dir, up, true, 0.2f, sead::Mathf::pi2(),
                                       0.0f);
}

void EscapeBackTurn::startTurn(s32 turn_speed) {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    mTimer.reset(static_cast<f32>(turn_speed), -1.0f);
    mTurnDir = *mTurnDir_d;

    const sead::Vector3f up = getUpDir(cc);
    turnTowardsTarget(up);

    mSpeedVFR.value = *mMoveSpeed_s;
    mSpeedVFR.prev_value = *mMoveSpeed_s;
    uking::act::setCharacterControllerFrontDir(cc, mTurnDir);
}

void EscapeBackTurn::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    switch (mState) {
    case 0: {
        const sead::Vector3f up = getUpDir(cc);

        turnTowardsTarget(up);
        uking::act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
        mSpeedVFR *= 0.65f;
        mSpeedVFR.updateStats();
        cc->setSpeed(mSpeedVFR.value * 30.0f);

        uking::ai::ASHoldEvent event;
        if (uking::ai::checkASHoldEventStart(mActor, 0x29, &event, 0, 0)) {
            mState = 1;
            startTurn(static_cast<s32>(event.mDuration));
        }
        break;
    }
    case 1: {
        const sead::Vector3f up = getUpDir(cc);

        uking::act::getActorRotationMatrix(&mRotationMtx, mActor);
        mTimer.update();
        uking::act::rotateMtx33TowardsDirOverTimeWithTurnDir(&mRotationMtx, mTurnDir, up, up, true,
                                                             true, mTimer.value);
        mSpeedVFR *= 0.99f;
        mSpeedVFR.updateStats();
        uking::act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
        cc->setSpeed(mSpeedVFR.value * 30.0f);

        if (isFinishedAS(0, 0))
            setFinished();
        break;
    }
    }
}

bool EscapeBackTurn::isChangeable() const {
    return false;
}

}  // namespace uking::action
