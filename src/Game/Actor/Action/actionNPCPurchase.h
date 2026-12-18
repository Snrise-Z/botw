#pragma once

#include "Game/Actor/actNpcShopData.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCPurchase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCPurchase, ksys::act::ai::Action)
public:
    explicit NPCPurchase(const InitArg& arg);
    ~NPCPurchase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

protected:
    void calc_() override;

    act::NpcShopData mShopData;  // 0x20

    // The constructor zeroes these fields, but no decompiled function reads them.
    u8 _40{};     // 0x40
    u8 _41{};     // 0x41
    void* _48{};  // 0x48
};
KSYS_CHECK_SIZE_NX150(NPCPurchase, 0x50);

}  // namespace uking::action
