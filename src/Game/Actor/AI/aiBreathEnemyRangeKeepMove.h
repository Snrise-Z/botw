#pragma once

#include "Game/Actor/AI/aiEnemyRangeKeepMove.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class BreathEnemyRangeKeepMove : public EnemyRangeKeepMove {
    SEAD_RTTI_OVERRIDE(BreathEnemyRangeKeepMove, EnemyRangeKeepMove)
public:
    explicit BreathEnemyRangeKeepMove(const InitArg& arg);
    ~BreathEnemyRangeKeepMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    void sleepPartsActor();
    bool isPartsActorActive() const;

    // static_param at offset 0x110
    const int* mEnlargeTime_s{};
    // static_param at offset 0x118
    const float* mAttackRatio_s{};
    // static_param at offset 0x120
    const float* mBreathSize_s{};
    // static_param at offset 0x128
    sead::SafeString mBreathName_s{};
    // static_param at offset 0x138
    sead::SafeString mBaseNode_s{};
    // static_param at offset 0x148
    const int* mLoopTime_s{};
    // static_param at offset 0x150
    const float* mBreathEndDist_s{};
    // static_param at offset 0x158
    const int* mBreathMinTime_s{};

    /* 0x160 */ ksys::Timer mBreathLoopTimer{0.0f, 0.0f};
    /* 0x16c */ bool mBreathInterrupted{};
};
KSYS_CHECK_SIZE_NX150(BreathEnemyRangeKeepMove, 0x170);

}  // namespace uking::ai
