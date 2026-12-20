#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwitchTimer : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SwitchTimer, ksys::act::ai::Ai)
public:
    explicit SwitchTimer(const InitArg& arg);
    ~SwitchTimer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // map_unit_param at offset 0x38
    const float* mWaitTime_m{};
    // 0x40: time elapsed since the current switch state was entered, chased towards mWaitTime_m.
    f32 mWaitTimer{};
};
KSYS_CHECK_SIZE_NX150(SwitchTimer, 0x48);

}  // namespace uking::ai
