#pragma once

#include "Game/Actor/System/actRearmingAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NewMannequinRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NewMannequinRoot, ksys::act::ai::Ai)
public:
    explicit NewMannequinRoot(const InitArg& arg);
    ~NewMannequinRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // map_unit_param at offset 0x38
    const int* mArmorDyeColor_m{};
    // map_unit_param at offset 0x40
    const int* mShopSellType_m{};

private:
    /* 0x48 */ act::RearmingAttentionBinder mAttentionBinder;
};
KSYS_CHECK_SIZE_NX150(NewMannequinRoot, 0x88);

}  // namespace uking::ai
