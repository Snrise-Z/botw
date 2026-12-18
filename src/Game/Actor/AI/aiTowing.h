#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class Towing : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(Towing, ksys::act::ai::Ai)
public:
    explicit Towing(const InitArg& arg);
    ~Towing() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns whether the towing dash may start: the actor has to be on the ground and the
    /// dash state has to allow a transition.
    bool canDash() const;
    /// Returns whether the dash timer has passed the point at which the dash ends.
    bool hasDashTimerEnded() const;
    /// Writes the distance to the air wall ahead to @a out_distance and its direction to
    /// @a out_result (0: none, 1: right, 2: left).
    void checkAirWallDistance(f32* out_distance, s32* out_result) const;

    virtual void updateDashState();
    virtual void updateChildAndTargetSpeed();
    virtual void updateVelocity();
    virtual void updateAnimationKeys();
    virtual void updateExtra();

    // 0x38
    s32 mDashState{};
    // 0x3c
    f32 mSpeed{};
    // 0x40
    f32 mAddSpeed{};
    // 0x44
    f32 mTowingParam{};
    // 0x48
    /// Turn command: x is the turn speed and y is the turn rate.
    sead::Vector2f mTurn = sead::Vector2f::zero;
    // 0x50
    ksys::Timer mStopTowingTimer;
    // 0x5c
    ksys::Timer mKeepTimer;
    // 0x68
    ksys::Timer mDashTimer;
    // 0x74
    u8 _74[1]{};
    // 0x75
    bool mReleased{};
    // 0x76
    u8 _76[2]{};

    // static_param at offset 0x78
    const int* mKeepMaxTime_s{};
    // static_param at offset 0x80
    const int* mStopTowingDef_s{};
    // static_param at offset 0x88
    const float* mMaxSpeed_s{};
    // static_param at offset 0x90
    const float* mInitSpeed_s{};
    // static_param at offset 0x98
    const float* mAddSpeed_s{};
    // static_param at offset 0xa0
    const float* mStandardSpeed_s{};
    // static_param at offset 0xa8
    const float* mBrakeDecSpeed_s{};
    // static_param at offset 0xb0
    const float* mAttFrontRate_s{};
    // static_param at offset 0xb8
    const float* mSandCheckLength_s{};
    // static_param at offset 0xc0
    const float* mSandCheckAngle_s{};
};

}  // namespace uking::ai
