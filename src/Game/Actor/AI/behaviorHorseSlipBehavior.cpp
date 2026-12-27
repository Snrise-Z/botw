#include "Game/Actor/AI/behaviorHorseSlipBehavior.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actRideable.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::behavior {

HorseSlipBehavior::HorseSlipBehavior(const InitArg& arg) : Behavior(arg) {}

HorseSlipBehavior::~HorseSlipBehavior() = default;

bool HorseSlipBehavior::init_(sead::Heap* heap) {
    return true;
}

// NON_MATCHING: The requested/current gear selection feeds the switch without a stack spill.
void HorseSlipBehavior::applySlipAngleForGear(ksys::phys::CharacterController* cc,
                                              const act::Rideable* rideable) {
    const auto& as = rideable->mASController;
    switch (as.mRequestedGear != 0 ? as.mRequestedGear : as.mCurrentGear) {
    case 0:
        cc->setSlipAngleDeg(*mSlipAngleDeg_s);
        break;
    case 1:
        cc->setSlipAngleDeg(*mSlipAngleDegGear1_s);
        break;
    case 2:
        cc->setSlipAngleDeg(*mSlipAngleDegGear2_s);
        break;
    case 3:
        cc->setSlipAngleDeg(*mSlipAngleDegGear3_s);
        break;
    case 4:
        cc->setSlipAngleDeg(*mSlipAngleDegGearTop_s);
        break;
    }
}

// NON_MATCHING: Reordered normal loads and a direct boolean result for the slope test.
bool HorseSlipBehavior::isOnSlipSlope(const ksys::phys::CharacterController* cc) const {
    sead::Vector3f normal;
    if (!cc->getGroundNormalMaybe(&normal) || !(normal.dot(cc->mVelocity) < 0.0f))
        return false;

    const f32 angle =
        sead::Mathf::rad2deg(sead::Mathf::acos(sead::Mathf::clamp(normal.y, -1.0f, 1.0f)));
    if (angle >= *mMaxSlipAngleDeg_s)
        return true;
    if (angle <= *mSlipAngleDegGear2_s)
        return false;

    // Below the maximum slope, account for how directly the horse is moving uphill.
    auto side = sead::Vector3f::ey.cross(cc->mVelocity);
    side.normalize();
    const f32 lateral = side.dot(normal);
    const f32 y =
        normal.y * sead::Mathf::rsqrt(1.0f - sead::Mathf::clampMax(lateral * lateral, 1.0f));
    const f32 uphill = sead::Mathf::rad2deg(sead::Mathf::acos(sead::Mathf::clamp(y, -1.0f, 1.0f)));
    const f32 weight =
        (*mMaxSlipAngleDeg_s - angle) / (*mMaxSlipAngleDeg_s - *mSlipAngleDegGear2_s);
    return angle + (uphill - angle) * weight > *mSlipAngleDegGear2_s;
}

void HorseSlipBehavior::loadParams() {
    getF32(&mSlipAngleDeg_s, "SlipAngleDeg");
    getF32(&mSlipAngleDegGear1_s, "SlipAngleDegGear1");
    getF32(&mSlipAngleDegGear2_s, "SlipAngleDegGear2");
    getF32(&mSlipAngleDegGear3_s, "SlipAngleDegGear3");
    getF32(&mSlipAngleDegGearTop_s, "SlipAngleDegGearTop");
    getF32(&mSlipEndAngleDeg_s, "SlipEndAngleDeg");
    getF32(&mMaxSlipAngleDeg_s, "MaxSlipAngleDeg");
    getF32(&mSlipFramesThreshold_s, "SlipFramesThreshold");
    getF32(&mSlipValueThreshold_s, "SlipValueThreshold");
    getF32(&mSlipRecoveryFactor_s, "SlipRecoveryFactor");
    getF32(&mSlipVelocityMax_s, "SlipVelocityMax");
    getF32(&mSlipVelocityAddScale_s, "SlipVelocityAddScale");
    getF32(&mSlipSpeedAttn_s, "SlipSpeedAttn");
    getF32(&mLimitGear1FrameThreshold_s, "LimitGear1FrameThreshold");
}

}  // namespace uking::behavior
