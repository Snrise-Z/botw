#include "Game/Actor/Action/actionFloatWait.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

FloatWait::FloatWait(const InitArg& arg) : WaterFloatBase(arg) {}

FloatWait::~FloatWait() = default;

bool FloatWait::init_(sead::Heap* heap) {
    return WaterFloatBase::init_(heap);
}

void FloatWait::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterFloatBase::enter_(params);
    mFlags.reset(Flag::Changeable);

    if (auto* cc = mActor->getCharacterController()) {
        if (mActor->getInWater()) {
            const f32 pos_y = mActor->getMtx().getTranslation().y;
            const f32 surface_y = mActor->getWaterSurfaceY();
            if (surface_y - pos_y >= *mInWaterDepth_s)
                cc->setMotionType(ksys::act::MotionType::Hover);
            else
                cc->setMotionType(ksys::act::MotionType::InAir);
        } else {
            cc->setMotionType(ksys::act::MotionType::InAir);
        }
        cc->setSpeed(0.0f);
    }

    if (!mASKeyName_s.isEmpty())
        playAS(mASKeyName_s.cstr(), true, 0, 0, -1.0f);
}

void FloatWait::leave_() {
    WaterFloatBase::leave_();
}

void FloatWait::loadParams_() {
    WaterFloatBase::loadParams_();
    getStaticParam(&mWaterEffectSpeedRate_s, "WaterEffectSpeedRate");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

void FloatWait::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    if (mActor->getInWater()) {
        const f32 pos_y = mActor->getMtx().getTranslation().y;
        const f32 surface_y = mActor->getWaterSurfaceY();
        if (surface_y - pos_y >= *mInWaterDepth_s) {
            cc->setMotionType(ksys::act::MotionType::Hover);
            cc->setAngularVelocity(sead::Vector3f::zero);

            if (cc->mState == 1 || cc->mFlags1.isOnBit(4)) {
                cc->addImpulse(sead::Vector3f(0.0f, -0.1f, 0.0f) * cc->getMass());
            } else {
                WaterFloatBase::calc_();
            }

            const f32 delta = ksys::VFR::instance()->getDeltaFrame();
            cc->addImpulse(cc->mMoveVelocity * delta * cc->getMass() * *mWaterEffectSpeedRate_s);

            uking::act::dampCharacterControllerVelocityExceptAlongDir(cc, -sead::Vector3f::ey,
                                                                      0.9f);
            uking::act::dampCharacterControllerAngularVelocity(cc, 0.8f);
            return;
        }
    }

    if (cc->getState() == 3)
        cc->setMotionType(ksys::act::MotionType::InAir);

    uking::act::dampCharacterControllerVelocityExceptAlongDir(cc, -sead::Vector3f::ey, 0.8f);
    uking::act::dampCharacterControllerAngularVelocity(cc, 0.8f);
    cc->setSpeed(0.0f);
    uking::act::setCharacterControllerFrontDir(cc, mActor->getMtx().getBase(2));
}

}  // namespace uking::action
