#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EventOpenGetDemo : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EventOpenGetDemo, ksys::act::ai::Action)
public:
    explicit EventOpenGetDemo(const InitArg& arg);
    ~EventOpenGetDemo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    bool* mIsInvalidOpenPouch_d{};
    // Set once the get-demo screen has been shown.
    bool mGetDemoShown = false;  // 0x28
    // Set while the get-demo screen is being waited on to close.
    bool mGetDemoWaitingForClose = false;  // 0x29
};

}  // namespace uking::action
