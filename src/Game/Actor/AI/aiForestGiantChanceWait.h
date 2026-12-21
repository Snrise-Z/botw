#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ForestGiantChanceWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ForestGiantChanceWait, ksys::act::ai::Ai)
public:
    explicit ForestGiantChanceWait(const InitArg& arg);
    ~ForestGiantChanceWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    bool isChangeable() const override;
    void loadParams_() override;

protected:
    void changeToChanceOrStandby();
    void changeToStandby(bool skipCountUp);

    // static_param at offset 0x38
    const int* mChanceRate_s{};
    // static_param at offset 0x40
    const int* mCorrectRate_s{};
    // static_param at offset 0x48
    const float* mTurnStartAngle_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // Accumulates failed chance rolls; it raises the chance rate for later rolls.
    s32 mChanceCount = 0;  // 0x58
    // Set once the chance has been rolled so it is not rolled again.
    bool mIsChanceRolled = false;  // 0x5c
};
KSYS_CHECK_SIZE_NX150(ForestGiantChanceWait, 0x60);

}  // namespace uking::ai
