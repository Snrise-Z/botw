#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class WaitForKeyInput : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WaitForKeyInput, ksys::act::ai::Action)
public:
    explicit WaitForKeyInput(const InitArg& arg);
    ~WaitForKeyInput() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mValidInput_d{};
    // 0x28: pad bits that finish the action when triggered on the touch controller
    u32 mPadTrigMask{};
    // 0x2c: pad bits that finish the action when triggered on the touch controller wrapper
    u32 mWrapperTrigMask{};
};

}  // namespace uking::action
