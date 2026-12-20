#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class LastBossThunderSign : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LastBossThunderSign, ksys::act::ai::Action)
public:
    explicit LastBossThunderSign(const InitArg& arg);
    ~LastBossThunderSign() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mSignTime_s{};
    // 0x28: time left until the action finishes
    ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(LastBossThunderSign, 0x38);

}  // namespace uking::action
