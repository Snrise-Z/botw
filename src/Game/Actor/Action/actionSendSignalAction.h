#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class SendSignalAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SendSignalAction, ksys::act::ai::Action)
public:
    explicit SendSignalAction(const InitArg& arg);
    ~SendSignalAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mSignalType_d{};
    // dynamic_param at offset 0x28
    bool* mValue_d{};
    // 0x30: counts down the time left for the basic signal change to take effect.
    ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(SendSignalAction, 0x40);

}  // namespace uking::action
