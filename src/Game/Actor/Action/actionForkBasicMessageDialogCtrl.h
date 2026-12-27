#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkBasicMessageDialogCtrl : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkBasicMessageDialogCtrl, ksys::act::ai::Action)
public:
    explicit ForkBasicMessageDialogCtrl(const InitArg& arg);
    ~ForkBasicMessageDialogCtrl() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // aitree_variable at offset 0x20
    void* mSimpleDialogUnit_a{};

    // Address of the AI tree pointer slot, retained only on successful acquisition.
    void** mAcquiredDialogSlot = nullptr;
};
KSYS_CHECK_SIZE_NX150(ForkBasicMessageDialogCtrl, 0x30);

}  // namespace uking::action
