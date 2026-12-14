#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AnimalRangeKeepMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AnimalRangeKeepMove, ksys::act::ai::Ai)
public:
    explicit AnimalRangeKeepMove(const InitArg& arg);
    ~AnimalRangeKeepMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    f32 getTargetDistance() const;

    // All of these children receive the current enemy target position.
    void changeToApproach();
    void changeToLeave();
    void changeToNormal();

    // static_param at offset 0x38
    const int* mBattleEndTimerMin_s{};
    // static_param at offset 0x40
    const int* mBattleEndTimerMax_s{};
    // static_param at offset 0x48
    const float* mCloseStartDist_s{};
    // static_param at offset 0x50
    const float* mCloseEndDist_s{};
    // static_param at offset 0x58
    const float* mLeaveStartDist_s{};
    // static_param at offset 0x60
    const float* mLeaveEndDist_s{};
    // static_param at offset 0x68
    const float* mBattleEndDist_s{};
    // 0x70
    f32 mBattleEndTimer{};
    // 0x74
    s32 mBattleEndTimerMin{};
    // 0x78
    s32 mBattleEndTimerMax{};
    // 0x7c
    sead::Vector3f mTargetPos;
};
KSYS_CHECK_SIZE_NX150(AnimalRangeKeepMove, 0x88);

}  // namespace uking::ai
