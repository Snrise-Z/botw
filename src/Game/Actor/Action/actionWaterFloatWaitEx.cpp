#include "Game/Actor/Action/actionWaterFloatWaitEx.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyAccessor.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

WaterFloatWaitEx::WaterFloatWaitEx(const InitArg& arg) : WaterFloatWait(arg) {}

WaterFloatWaitEx::~WaterFloatWaitEx() = default;

bool WaterFloatWaitEx::init_(sead::Heap* heap) {
    return WaterFloatWait::init_(heap);
}

// NON_MATCHING: The initial velocity store pairs X with the zero Y instead of pairing Y with Z.
void WaterFloatWaitEx::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterFloatWait::enter_(params);

    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    {
        sead::Vector3f velocity;
        cc->getRigidBodyAccessor().getLinearVelocity(&velocity);
        mAdditionalVelocity = {velocity.x, 0.0f, velocity.z};
    }
    const f32 initial_speed = mAdditionalVelocity.normalize();
    const f32 speed = sead::Mathf::clamp(initial_speed, 0.0f, *mAdditionalVelocityMax_s * 30.0f);
    const f32 dot = mActor->getMtx().getBase(2).dot(mAdditionalVelocity);
    const f32 ratio = sead::Mathf::clamp((dot + 1.0f) * 0.6f, 0.0f, 1.0f);
    const f32 length = mAdditionalVelocity.length();
    if (length > 0.0f)
        mAdditionalVelocity *= (speed * ratio) / length;

    mAdditionalAngularVelocity = cc->getAngularVelocity();
}

void WaterFloatWaitEx::leave_() {
    WaterFloatWait::leave_();
}

void WaterFloatWaitEx::loadParams_() {
    WaterFloatWait::loadParams_();
    getStaticParam(&mAdditionalPosReduceRatio_s, "AdditionalPosReduceRatio");
    getStaticParam(&mAdditionalAngleReduceRatio_s, "AdditionalAngleReduceRatio");
    getStaticParam(&mAdditionalVelocityMax_s, "AdditionalVelocityMax");
    getStaticParam(&mWaterEffectSpeedRate_s, "WaterEffectSpeedRate");
}

void WaterFloatWaitEx::calc_() {
    WaterFloatWait::calc_();

    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    mAdditionalVelocity *= sead::Mathf::pow(*mAdditionalPosReduceRatio_s, delta);
    cc->setVelocity(cc->getVelocity() + mAdditionalVelocity);

    mAdditionalAngularVelocity *= sead::Mathf::pow(*mAdditionalAngleReduceRatio_s, delta);
    cc->setAngularVelocity(cc->getAngularVelocity() + mAdditionalAngularVelocity);

    if (!mActor->getInWater())
        return;

    const f32 pos_y = mActor->getMtx().getTranslation().y;
    const f32 depth = mActor->getWaterSurfaceY() - pos_y;
    if (depth >= *mInWaterDepth_s && *mWaterEffectSpeedRate_s > sead::Mathf::epsilon()) {
        if (cc->mState == 1 || cc->mFlags1.isOnBit(4))
            cc->addImpulse(sead::Vector3f(0.0f, -0.1f, 0.0f) * cc->getMass());

        const f32 dt = ksys::VFR::instance()->getDeltaFrame();
        cc->addImpulse(cc->mMoveVelocity * dt * cc->getMass() * *mWaterEffectSpeedRate_s);
    }
}

}  // namespace uking::action
