#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EventOpenMessageTips : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EventOpenMessageTips, ksys::act::ai::Action)
public:
    explicit EventOpenMessageTips(const InitArg& arg);
    ~EventOpenMessageTips() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mTipsType_d{};
    // dynamic_param at offset 0x28
    sead::SafeString mMessageId_d{};
    // Set while the tips screen is shown.
    bool mTipsShown = false;  // 0x38
    // Set while the tips screen is being waited on to close.
    bool mTipsWaitingForClose = false;  // 0x39
};

}  // namespace uking::action
