#pragma once

#include <prim/seadBitFlag.h>
#include "Game/Actor/Action/actionRandomMoveAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {
class NPC;
}

namespace uking::action {

class NPCTargetMove : public RandomMoveAction {
    SEAD_RTTI_OVERRIDE(NPCTargetMove, RandomMoveAction)
public:
    explicit NPCTargetMove(const InitArg& arg);
    ~NPCTargetMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    s32 collectTargetPosCandidates(TargetPosCandidateList* list,
                                   ksys::phys::NavMeshCharacter* nav_mesh) override;
    virtual void playMoveAS();
    virtual sead::SafeString getMoveASName() const;

    // static_param at offset 0x38
    const int* mUpdateTargetPosInterval_s{};
    // static_param at offset 0x40
    const int* mWallHitTime_s{};
    // static_param at offset 0x48
    const int* mStopTime_s{};
    // static_param at offset 0x50
    const float* mGoalDistance_s{};
    // static_param at offset 0x58
    const float* mRunGoalDistance_s{};
    // static_param at offset 0x60
    const float* mDistOnFailure_s{};
    // static_param at offset 0x68
    const bool* mIsPathOptimization_s{};
    // static_param at offset 0x70
    const bool* mIsShelterFromRain_s{};
    // static_param at offset 0x78
    sead::SafeString mASKeyName_s{};
    // dynamic_param at offset 0x88
    sead::Vector3f* mTargetPos_d{};

private:
    /// The steering PID reads its tuning values by reference and retains three samples of state.
    struct TurnPID {
        static constexpr f32 cIntegralLimit = 0.0f;
        static constexpr f32 cIntegralDecay = 0.0f;
        static constexpr f32 cDerivativeRate = 1.0f;

        const f32* proportional_gain;
        const f32* integral_gain;
        const f32* derivative_gain;
        const f32* integral_limit = &cIntegralLimit;
        const f32* integral_decay = &cIntegralDecay;
        const f32* derivative_rate = &cDerivativeRate;
        f32 integral = 0.0f;
        f32 previous_error = 0.0f;
        f32 filtered_delta = 0.0f;
    };
    KSYS_CHECK_SIZE_NX150(TurnPID, 0x40);

    /// Smoothing applied to the clamped steering output for the turn AS key.
    struct TurnFilter {
        const f32* rate;
        f32 value = 0.0f;
    };
    KSYS_CHECK_SIZE_NX150(TurnFilter, 0x10);

    /* 0x090 */ act::NPC* mNPC = nullptr;
    /* 0x098 */ sead::BitFlag8 mMoveFlags;
    /* 0x0a0 */ sead::FixedSafeString<32> mSwimASName;
    /* 0x0d8 */ ksys::Timer mMoveStartDelay;
    /* 0x0e4 */ ksys::Timer mWalkUnderShelterDelay;
    /* 0x0f0 */ ksys::Timer mWallHitTimer;
    /* 0x0fc */ ksys::Timer mStopTimer;
    /* 0x108 */ ksys::Timer mPathTimeout;
    /* 0x114 */ ksys::Timer mWaitASDelay;
    /* 0x120 */ f32 mCurveSpeed = 1.309f;
    /* 0x124 */ f32 mRunScale = 1.0f;
    /* 0x128 */ TurnPID mTurnPID;
    /* 0x168 */ TurnFilter mTurnFilter;
};
KSYS_CHECK_SIZE_NX150(NPCTargetMove, 0x178);

}  // namespace uking::action
