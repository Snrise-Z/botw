#include "Game/Actor/Action/actionTurnAndChargeAndShoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

TurnAndChargeAndShoot::TurnAndChargeAndShoot(const InitArg& arg) : ArrowChargeAndShoot(arg) {}

TurnAndChargeAndShoot::~TurnAndChargeAndShoot() = default;

bool TurnAndChargeAndShoot::init_(sead::Heap* heap) {
    return ArrowChargeAndShoot::init_(heap);
}

void TurnAndChargeAndShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ArrowChargeAndShoot::enter_(params);
    mTurnDirectionSign = 0;
    act::getActorRotationMatrix(&mRotationMtx, mActor);
    mTurnSpeed.value = mTurnSpeed.prev_value = mActor->getAngVelocity().length();
}

void TurnAndChargeAndShoot::leave_() {
    ArrowChargeAndShoot::leave_();
}

void TurnAndChargeAndShoot::loadParams_() {
    ArrowChargeAndShoot::loadParams_();
    getStaticParam(&mRotSpeed_s, "RotSpeed");
}

void TurnAndChargeAndShoot::calc_() {
    ArrowChargeAndShoot::calc_();
}

void TurnAndChargeAndShoot::applyMoveReduce() {
    applyMoveReduceToCharacterController();

    auto* actor = mActor;
    auto* as_list = actor->getASList();
    act::getActorRotationMatrix(&mRotationMtx, actor);
    if (as_list && ai::checkASHoldEventActive(actor, 41, nullptr, 0, 0) &&
        mTurnDirectionSign == 0 && actor->getAngVelocity().length() < sead::Mathf::deg2rad(1.0f)) {
        mTurnDirectionSign = getTurnDirectionSign();
    }
    turnTowardTarget();
}

s32 TurnAndChargeAndShoot::getTurnDirectionSign() const {
    sead::Vector3f rotation;
    const auto& mtx = mActor->getMtx();
    const auto pos = mtx.getTranslation();
    auto dir = *mTargetPos_d;
    dir -= pos;
    dir.normalize();
    ksys::util::calcRotationVector(&rotation, mtx.getBase(2), dir, sead::Vector3f::ey);
    if (rotation.x < 0.0f && rotation.z < 0.0f)
        rotation = -rotation;
    if (rotation.y == 0.0f)
        return 0;
    return rotation.y > 0.0f ? 1 : -1;
}

static sead::Vector3f getUpDirection(ksys::act::Actor* actor) {
    sead::Vector3f gravity;
    act::getActorGravity(&gravity, actor);
    auto up = -gravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

void TurnAndChargeAndShoot::turnTowardTarget() {
    auto* actor = mActor;
    const s32 sign = mTurnDirectionSign;
    if (sign == 0) {
        act::reduceAngularVelocityByRatio(actor, *mStopRotSpeedRatio_s);
        mTurnSpeed.value = mTurnSpeed.prev_value = actor->getAngVelocity().length();
        return;
    }

    // Crossing the target ends the turn after this frame's rotation.
    if (getTurnDirectionSign() * sign <= 0)
        mTurnDirectionSign = 0;

    mTurnSpeed.lerp(*mRotSpeed_s, 0.16f, *mRotSpeed_s / 10.0f);
    mTurnSpeed.updateStats();

    const auto up = getUpDirection(actor);
    const auto pos = actor->getMtx().getTranslation();
    auto dir = *mTargetPos_d;
    dir -= pos;
    dir.normalize();
    act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, 0.12f, mTurnSpeed.value,
                                mTurnSpeed.value / 10.0f);
    act::setActorRotationMatrix(&mRotationMtx, actor);
}

}  // namespace uking::action
