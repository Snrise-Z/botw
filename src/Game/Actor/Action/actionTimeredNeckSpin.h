#pragma once

#include "Game/Actor/Action/actionNeckSpin.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class TimeredNeckSpin : public NeckSpin {
    SEAD_RTTI_OVERRIDE(TimeredNeckSpin, NeckSpin)
public:
    explicit TimeredNeckSpin(const InitArg& arg);
    ~TimeredNeckSpin() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Returns the current (smoothed) spin speed.
    f32 getSpinSpeed() const override;

protected:
    void calc_() override;

    // static_param at offset 0x68
    const int* mTime_s{};
    // static_param at offset 0x70
    const float* mSpinSpeedRatio_s{};
    // static_param at offset 0x78
    const float* mInitSpinSpeed_s{};
    // 0x80
    ksys::VFRValue mSpinSpeedVFR;
    // 0x8c
    ksys::Timer mTimer;
};

}  // namespace uking::action
