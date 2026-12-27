#pragma once

#include "Game/Actor/AI/aiGuardianAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GuardianTargetLost : public GuardianAI {
    SEAD_RTTI_OVERRIDE(GuardianTargetLost, GuardianAI)
public:
    explicit GuardianTargetLost(const InitArg& arg);
    ~GuardianTargetLost() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    sead::Vector3f mTargetPos = sead::Vector3f::zero;
    sead::Vector3f mNextSearchPos = sead::Vector3f::zero;
    s32 mLostCount{};
    f32 mStuckTime{};
    sead::Vector3f mPrevPos = sead::Vector3f::zero;

    // static_param at offset 0x68
    const int* mLostCountMax_s{};
    // static_param at offset 0x70
    const float* mMoveRange_s{};
    // static_param at offset 0x78
    const float* mBackOffset_s{};
    // static_param at offset 0x80
    const float* mAirThreshold_s{};
};
KSYS_CHECK_SIZE_NX150(GuardianTargetLost, 0x88);

}  // namespace uking::ai
