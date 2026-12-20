#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCDyeShopSelectMaterial : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCDyeShopSelectMaterial, ksys::act::ai::Action)
public:
    explicit NPCDyeShopSelectMaterial(const InitArg& arg);
    ~NPCDyeShopSelectMaterial() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Number of frames spent waiting before the shop screen may be used.
    s32 mCounter{};  // 0x1c
};
KSYS_CHECK_SIZE_NX150(NPCDyeShopSelectMaterial, 0x20);

}  // namespace uking::action
