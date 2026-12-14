#include "Game/Actor/Action/actionFall.h"

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

Fall::Fall(const InitArg& arg) : ActionEx(arg) {}

Fall::~Fall() = default;

void Fall::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mASName_s.isEmpty())
        playAS(mASName_s.cstr(), false, 0, 0, -1.0f);

    const sead::Vector3f& ang_velocity = mActor->getAngVelocity();
    mAngularVelocity.value = ang_velocity;
    mAngularVelocity.prev_value = ang_velocity;

    mFrontDir = mActor->getVelocity();
    mFrontDir.y = 0.0f;
    const f32 speed = mFrontDir.normalize();
    mSpeed.value = speed;
    mSpeed.prev_value = speed;

    if (auto* cc = mActor->getCharacterController())
        uking::act::setCharacterControllerFrontDir(cc, mFrontDir);

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetFlags.setBit(18);
}

void Fall::leave_() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetFlags.resetBit(18);
}

void Fall::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mASName_s, "ASName");
}

void Fall::calc_() {
    mSpeed *= 0.992f;
    mSpeed.updateStats();
    mAngularVelocity.lerp(sead::Vector3f::zero, 0.12f);
    mAngularVelocity.updateStats();

    if (auto* cc = mActor->getCharacterController()) {
        cc->setSpeed(mSpeed.value * 30.0f);
        cc->setAngularVelocity(mAngularVelocity.value * 30.0f);
    }
}

bool Fall::isChangeable() const {
    return false;
}

// NON_MATCHING: the actor pointer is reloaded instead of being cached across the calls, and the
// subtraction operands are assigned to the opposite registers.
bool Fall::isFinished() const {
    if (uking::act::isBgGroundHit(mActor, false))
        return true;

    if (*mInWaterDepth_s >= 0.0f) {
        f32 depth;
        if (auto* cc = mActor->getCharacterController())
            depth = cc->mWaterDepth;
        else if (mActor->getInWater())
            depth = mActor->getWaterSurfaceY() - mActor->getMtx().getTranslation().y;
        else
            depth = 0.0f;

        return depth >= *mInWaterDepth_s;
    }

    return false;
}

}  // namespace uking::action
