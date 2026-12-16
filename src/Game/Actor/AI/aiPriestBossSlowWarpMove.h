#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PriestBossSlowWarpMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PriestBossSlowWarpMove, ksys::act::ai::Ai)
public:
    explicit PriestBossSlowWarpMove(const InitArg& arg);
    ~PriestBossSlowWarpMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

protected:
    // static_param at offset 0x38
    const float* mAfterImage0AppearFrame_s{};
    // static_param at offset 0x40
    const float* mAfterImage1AppearFrame_s{};
    // static_param at offset 0x48
    const float* mAppearFrame_s{};
    // static_param at offset 0x50
    const bool* mTurnFirst_s{};
    // dynamic_param at offset 0x58
    float* mCurrentFrame_d{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x68
    sead::Vector3f* mMoveDstPos_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mAfterImage0Pos_d{};
    // dynamic_param at offset 0x78
    sead::Vector3f* mAfterImage1Pos_d{};

    /// Positions the boss warps through, in the order after image 0, after image 1, destination.
    /* 0x80 */ sead::SafeArray<sead::Vector3f, 3> mStagePositions{
        {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}};
    /// Index of the stage the boss is currently warping through.
    /* 0xa4 */ s32 mStage = 0;
    /// Whether the stage 0 turn requested by the "TurnFirst" parameter is still pending.
    /* 0xa8 */ bool mIsFirstTurn = false;
};
KSYS_CHECK_SIZE_NX150(PriestBossSlowWarpMove, 0xb0);

}  // namespace uking::ai
