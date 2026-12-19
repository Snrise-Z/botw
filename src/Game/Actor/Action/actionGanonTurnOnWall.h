#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class GanonTurnOnWall : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GanonTurnOnWall, ksys::act::ai::Action)
public:
    explicit GanonTurnOnWall(const InitArg& arg);
    ~GanonTurnOnWall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Damps the velocity of the actor's character controller by @a ratio, except along the
    /// controller's gravity direction.
    virtual void dampVelocity(f32 ratio);
    /// Writes the gravity direction of the actor's character controller to @a out, or the zero
    /// vector if the actor has no character controller.
    virtual void getGravityDir(sead::Vector3f* out);
    /// Whether the actor is allowed to finish turning towards the target.
    virtual bool canFinish();

    // static_param at offset 0x20
    const float* mRotSpd_s{};
    // static_param at offset 0x28
    const float* mFinRotate_s{};
    // static_param at offset 0x30
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x38
    const float* mBaseRotRatio_s{};
    // static_param at offset 0x40
    const bool* mIsChangeable_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    // 0x50
    /// Rotation speed in radians per frame, smoothed towards RotSpd and used as the maximum
    /// angle the actor may turn by. It is initialised from the actor's angular velocity.
    ksys::VFRValue mRotSpdVFR;
    // 0x5c
    sead::Matrix33f mRotationMtx;
};
KSYS_CHECK_SIZE_NX150(GanonTurnOnWall, 0x80);

}  // namespace uking::action
