#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class DistanceLostCheck : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DistanceLostCheck, ksys::act::ai::Ai)
public:
    explicit DistanceLostCheck(const InitArg& arg);
    ~DistanceLostCheck() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;
    virtual bool isTargetLost() const;

    /// @return whether the target is beyond the lost distance.
    bool isBeyondLostDistance() const;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mLostTimer_s{};
    // static_param at offset 0x40
    const int* mAddAwarenessRangeType_s{};
    // static_param at offset 0x48
    const float* mLostRange_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};

    // 0x58
    f32 mAwarenessRange{};
    // 0x5c
    f32 mLostTimer{};
    // 0x60
    s32 mLostTimerMin{};
    // 0x64
    s32 mLostTimerMax{};
};
KSYS_CHECK_SIZE_NX150(DistanceLostCheck, 0x68);

}  // namespace uking::ai
