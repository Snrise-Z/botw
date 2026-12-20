#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCArmorProcessing : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCArmorProcessing, ksys::act::ai::Action)
public:
    explicit NPCArmorProcessing(const InitArg& arg);
    ~NPCArmorProcessing() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mArmorProcessingRank_d{};
    // 0x28
    u8 _28 = 0;
    // 0x29: whether the shop armor processing screen has been opened already
    bool mOpenedShopArmorProcessing = false;
};
KSYS_CHECK_SIZE_NX150(NPCArmorProcessing, 0x30);

}  // namespace uking::action
