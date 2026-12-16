#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class BowChildDeviceAppear : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BowChildDeviceAppear, ksys::act::ai::Action)
public:
    explicit BowChildDeviceAppear(const InitArg& arg);
    ~BowChildDeviceAppear() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mInitSpeed_s{};
    // static_param at offset 0x28
    const float* mEndTime_s{};
    /// Set once the device has been launched by the first calc.
    /// offset 0x30
    bool mHasLaunched{};
    // offset 0x34
    ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(BowChildDeviceAppear, 0x40);

}  // namespace uking::action
