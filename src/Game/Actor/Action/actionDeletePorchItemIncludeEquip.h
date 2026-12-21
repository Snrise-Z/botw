#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DeletePorchItemIncludeEquip : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DeletePorchItemIncludeEquip, ksys::act::ai::Action)
public:
    explicit DeletePorchItemIncludeEquip(const InitArg& arg);
    ~DeletePorchItemIncludeEquip() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mDeleteNum_d{};
    // dynamic_param at offset 0x28
    sead::SafeString mPorchItemName_d{};
    /// Whether the pouch item was removed (or nothing had to be removed). The action fails when
    /// this is not set.
    /* 0x38 */ bool mIsItemRemoved{};
    /// Whether equipped items are included in the removal; updated by PauseMenuDataMgr::
    /// increasePouchNum when a removed item was equipped.
    /* 0x39 */ bool mIncludeEquipped{};
};
KSYS_CHECK_SIZE_NX150(DeletePorchItemIncludeEquip, 0x40);

}  // namespace uking::action
