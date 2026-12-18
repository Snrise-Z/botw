#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCSaleReception : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCSaleReception, ksys::act::ai::Action)
public:
    explicit NPCSaleReception(const InitArg& arg);
    ~NPCSaleReception() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    sead::SafeString mTableName_d{};

    /// Whether the shop data was initialised successfully in enter_().
    bool mHasShopData{};  // 0x30
    /// Number of frames spent waiting before the shop screen may be used.
    s32 mCounter{};  // 0x34
};
KSYS_CHECK_SIZE_NX150(NPCSaleReception, 0x38);

}  // namespace uking::action
