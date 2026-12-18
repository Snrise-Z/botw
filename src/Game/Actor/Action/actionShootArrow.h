#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class ShootArrow : public ActionEx {
    SEAD_RTTI_OVERRIDE(ShootArrow, ActionEx)
public:
    explicit ShootArrow(const InitArg& arg);
    ~ShootArrow() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

    bool isChangeable() const override;

    /// Plays the animation sequence for shooting an arrow.
    virtual void playShootAS();
    /// Shoots an arrow in the direction @a dir, from @a pos if one is given.
    virtual void shootArrow(sead::Vector3f* dir, sead::Vector3f* pos);
    virtual void applyMoveReduce();

protected:
    void calc_() override;

    /// Computes where to shoot towards (@a dir) and, if the shot is possible, where to shoot
    /// from (@a pos).
    /// @return whether @a pos was written
    bool calcShootTargetPos(sead::Vector3f* pos, sead::Vector3f* dir);
    void applyMoveReduceToCharacterController();
    void applyAngVelReduceToCharacterController();

    // static_param at offset 0x20
    const float* mStopSpeedRatio_s{};
    // static_param at offset 0x28
    const float* mStopRotSpeedRatio_s{};
    // static_param at offset 0x30
    const int* mWeaponIdx_s{};
    // static_param at offset 0x38
    const float* mOffsetRangeMin_s{};
    // static_param at offset 0x40
    const float* mOffsetRangeMax_s{};
    // static_param at offset 0x48
    const float* mOffsetRateByDist_s{};
    // static_param at offset 0x50
    const float* mOffsetRangeMinOutOfScreen_s{};
    // static_param at offset 0x58
    const float* mOffsetRangeMaxOutOfScreen_s{};
    // static_param at offset 0x60
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    // 0x78: the actor's speed
    ksys::VFRValue mSpeedVFR{0.0f};
    // 0x84: the angular velocity the character controller should be given
    ksys::VFRVec3f mAngularVelocityVFR;
    // 0xa8: the angular speed around the turn axis
    f32 mTurnAngularVelocity{};
    // 0xac: set once the arrow has been shot
    bool mHasShot{};
};
KSYS_CHECK_SIZE_NX150(ShootArrow, 0xb0);

}  // namespace uking::action
