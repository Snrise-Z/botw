#pragma once

#include "Game/Actor/AI/aiDistanceLostCheck.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LynelDistanceLostCheck : public DistanceLostCheck {
    SEAD_RTTI_OVERRIDE(LynelDistanceLostCheck, DistanceLostCheck)
public:
    explicit LynelDistanceLostCheck(const InitArg& arg);
    ~LynelDistanceLostCheck() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isTargetLost() const override;

protected:
    void calc_() override;

    /// Flag bit of the "LynelAIFlags" AI tree variable; while it is set the Lynel keeps its
    /// target even when it is beyond the lost distance.
    static constexpr s32 cFlagKeepTarget = 0x10;

    // aitree_variable at offset 0x68
    int* mLynelAIFlags_a{};
};

}  // namespace uking::ai
