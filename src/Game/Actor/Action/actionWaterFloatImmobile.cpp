#include "Game/Actor/Action/actionWaterFloatImmobile.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

WaterFloatImmobile::WaterFloatImmobile(const InitArg& arg) : WaterFloatBase(arg) {}

bool WaterFloatImmobile::init_(sead::Heap* heap) {
    return WaterFloatBase::init_(heap);
}

void WaterFloatImmobile::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterFloatBase::enter_(params);
}

void WaterFloatImmobile::leave_() {
    WaterFloatBase::leave_();
}

void WaterFloatImmobile::loadParams_() {
    WaterFloatBase::loadParams_();
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngleReduceRatio_s, "AngleReduceRatio");
}

void WaterFloatImmobile::calc_() {
    calcFloatSpeedY();

    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    const f32 delta = ksys::VFR::instance()->getDeltaFrame();

    sead::Vector3f velocity;
    cc->getVelocity(&velocity);

    const f32 pos_ratio = sead::Mathf::pow(*mPosReduceRatio_s, delta);
    velocity.x *= pos_ratio;
    velocity.z *= pos_ratio;
    velocity.y = mFloatSpeedY;
    cc->setVelocity(velocity);

    sead::Vector3f angular_velocity;
    cc->getAngularVelocity(&angular_velocity);

    const f32 angle_ratio = sead::Mathf::pow(*mAngleReduceRatio_s, delta);
    angular_velocity.x *= angle_ratio;
    angular_velocity.y *= angle_ratio;
    angular_velocity.z *= angle_ratio;
    cc->setAngularVelocity(angular_velocity);
}

}  // namespace uking::action
