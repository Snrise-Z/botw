#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCDyeShopReception : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCDyeShopReception, ksys::act::ai::Action)
public:
    explicit NPCDyeShopReception(const InitArg& arg);
    ~NPCDyeShopReception() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;

protected:
    void calc_() override;

    /// Whether the shop data was initialised successfully in enter_().
    bool mHasShopData{};  // 0x1c
    /// Number of frames spent waiting before the shop screen may be used.
    s32 mCounter{};  // 0x20
};
KSYS_CHECK_SIZE_NX150(NPCDyeShopReception, 0x28);

}  // namespace uking::action
