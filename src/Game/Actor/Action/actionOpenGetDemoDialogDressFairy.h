#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class OpenGetDemoDialogDressFairy : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(OpenGetDemoDialogDressFairy, ksys::act::ai::Action)
public:
    explicit OpenGetDemoDialogDressFairy(const InitArg& arg);
    ~OpenGetDemoDialogDressFairy() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // Set while the "get item" demo screen is being waited on to close.
    bool mGetDemoWaitingForClose = false;  // 0x1c
};

}  // namespace uking::action
