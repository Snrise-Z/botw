#pragma once

#include "Game/Actor/AI/aiWaitForTargetClose.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/StatisticsMgr.h"

namespace uking::ai {

class WaitForCloseOrWaterSide : public WaitForTargetClose {
    SEAD_RTTI_OVERRIDE(WaitForCloseOrWaterSide, WaitForTargetClose)
public:
    explicit WaitForCloseOrWaterSide(const InitArg& arg);
    ~WaitForCloseOrWaterSide() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    bool shouldFinishWait(f32 distance) override;

    // static_param at offset 0x58
    const float* mDistFromWater_s{};
    // 0x60
    ksys::StatisticsMgr::Stats* mWaterDistanceStats{};
};
KSYS_CHECK_SIZE_NX150(WaitForCloseOrWaterSide, 0x68);

}  // namespace uking::ai
