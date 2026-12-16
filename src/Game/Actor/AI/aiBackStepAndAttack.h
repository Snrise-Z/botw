#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class BackStepAndAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BackStepAndAttack, ksys::act::ai::Ai)
public:
    explicit BackStepAndAttack(const InitArg& arg);
    ~BackStepAndAttack() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Looks for a direction the actor can step back into. Writes the position the actor
    /// will step back to @a pos.
    /// @return whether a clear direction was found.
    bool findClearBackStepDir(sead::Vector3f* pos);

    // static_param at offset 0x38
    const int* mBackStepMax_s{};
    // static_param at offset 0x40
    const int* mTurnRepeatMax_s{};
    // static_param at offset 0x48
    const float* mBackStepMinDist_s{};
    // static_param at offset 0x50
    const float* mBackStepDist_s{};
    // static_param at offset 0x58
    const float* mFrontAngle_s{};
    // static_param at offset 0x60
    const float* mNoBackStepRange_s{};
    // dynamic_param at offset 0x68
    sead::Vector3f* mTargetPos_d{};

    /// How many times the actor has stepped back so far.
    // 0x70
    s32 mBackStepCount{};
    /// How many times in a row the actor has turned towards the target without attacking.
    // 0x74
    s32 mTurnCount{};
};
KSYS_CHECK_SIZE_NX150(BackStepAndAttack, 0x78);

}  // namespace uking::ai
