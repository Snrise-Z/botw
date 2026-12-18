#pragma once

#include <math/seadQuat.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Rotates a DLC cog wheel: the rotation speed and direction come from the gear manager, the
/// cog wheel itself is driven through the angular velocity of its rigid body.
class DgnObj_DLC_CogWheel_Rotate : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DgnObj_DLC_CogWheel_Rotate, ksys::act::ai::Action)
public:
    explicit DgnObj_DLC_CogWheel_Rotate(const InitArg& arg);
    ~DgnObj_DLC_CogWheel_Rotate() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    /// Plays the cog wheel's clockwise or counterclockwise animation. The original code calls this
    /// through the vtable, so it is virtual (it occupies the class's own vtable slot after calc_).
    virtual void playRotateAS();

    // static_param at offset 0x20
    const float* mTargetAngularDisplPerSec_s{};
    // dynamic_param at offset 0x28
    bool* mIsRegisteredFrame_d{};
    // map_unit_param at offset 0x30
    const float* mGearRatio_m{};
    // map_unit_param at offset 0x38
    const bool* mIsClockWiseRotation_m{};
    // aitree_variable at offset 0x40
    float* mRotationOffset_a{};

    /// Number of frames the cog wheel has been calculated for (stops counting at 2 unless the
    /// gear manager reports that the rotation is stopped).
    /* 0x48 */ s32 mCalcCount = 0;
    /// Gear manager rotation angle when the action was entered.
    /* 0x4c */ f32 mPrevAngle = 0.0f;
    /// Default physics frame delta; not read by any function of this class.
    /* 0x50 */ f32 mDefaultFrameDelta = 1.0f / 30.0f;
    /// Sign applied to the gear ratio: +1 for clockwise rotations, -1 otherwise.
    /* 0x54 */ f32 mRotationDirection = 1.0f;
    /// Inverse of the gear ratio, or 0 when the gear ratio is not positive.
    /* 0x58 */ f32 mInvGearRatio = 1.0f;
    /* 0x5c */ u32 _5c = 0;
    /// Axis the cog wheel's rotation is applied to.
    /* 0x60 */ sead::Vector3f mAxis{0.0f, 0.0f, 0.0f};
    /// Rotation of the cog wheel's rigid body when the action was entered.
    /* 0x6c */ sead::Quatf mRotation{1.0f, 0.0f, 0.0f, 0.0f};
    /// Inverse of mRotation.
    /* 0x7c */ sead::Quatf mInvRotation{1.0f, 0.0f, 0.0f, 0.0f};
    /// Rotation of the cog wheel since the action was entered.
    /* 0x8c */ sead::Quatf mRelativeRotation{1.0f, 0.0f, 0.0f, 0.0f};
    /// Motion type of the cog wheel's rigid body when the action was initialised.
    /* 0x9c */ ksys::phys::MotionType mMotionType{ksys::phys::MotionType::Invalid};
    /// Whether the deactivation flag of the cog wheel's rigid body has to be cleared on leave.
    /* 0xa0 */ bool mShouldClearDeactivationDisabled = false;
};
KSYS_CHECK_SIZE_NX150(DgnObj_DLC_CogWheel_Rotate, 0xa8);

}  // namespace uking::action
