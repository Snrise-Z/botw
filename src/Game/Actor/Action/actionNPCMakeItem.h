#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCMakeItem : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCMakeItem, ksys::act::ai::Action)
public:
    explicit NPCMakeItem(const InitArg& arg);
    ~NPCMakeItem() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mShopType_d{};
    // dynamic_param at offset 0x28
    bool* mIncludePorch_d{};

    /// Whether the make-item list of the shop table was loaded successfully.
    bool mHasMakeItemList{};  // 0x30
    /// Set once the make-item screen has been opened.
    bool mShopScreenOpen{};  // 0x31
};
KSYS_CHECK_SIZE_NX150(NPCMakeItem, 0x38);

}  // namespace uking::action
