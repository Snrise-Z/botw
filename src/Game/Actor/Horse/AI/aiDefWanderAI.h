#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class DefWanderAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DefWanderAI, ksys::act::ai::Ai)
public:
    explicit DefWanderAI(const InitArg& arg);
    ~DefWanderAI() override;

    bool isChangeable() const override;
    bool isFinished() const override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Resets mTimer to a random wait duration between mMinWaitTime_s and mMaxWaitTime_s,
    /// or disables it when no maximum wait time is set.
    void resetWaitTimer();
    /// Picks either the wait or the move action, depending on mChangeWaitRate_s.
    void changeToWaitOrMove();
    /// Switches to the move action, using mBasePos as the wander target.
    void changeToMove();

    // static_param at offset 0x38
    const int* mFinishChangeCount_s{};
    // static_param at offset 0x40
    const float* mChangeWaitRate_s{};
    // static_param at offset 0x48
    const float* mMaxWaitTime_s{};
    // static_param at offset 0x50
    const float* mMinWaitTime_s{};
    // static_param at offset 0x58
    const bool* mCheckWaitIsChangable_s{};

    // 0x60
    sead::Vector3f mBasePos;
    // 0x6c
    ksys::Timer mTimer;
    // 0x78
    s32 mChangeCount{};
};
KSYS_CHECK_SIZE_NX150(DefWanderAI, 0x80);

}  // namespace uking::ai
