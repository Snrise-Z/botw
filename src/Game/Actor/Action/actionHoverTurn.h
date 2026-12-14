#pragma once

#include "Game/Actor/Action/actionTurnBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace uking::action {

class HoverTurn : public TurnBase {
    SEAD_RTTI_OVERRIDE(HoverTurn, TurnBase)
public:
    explicit HoverTurn(const InitArg& arg);
    ~HoverTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void applyPosReduceRatio(f32 ratio) override;

    // static_param at offset 0x90
    const bool* mIsIgnoreSameAS_s{};
    // static_param at offset 0x98
    sead::SafeString mASKeyName_s{};
    // 0xa8
    ksys::act::CCAccessor mCCAccessor;
};

}  // namespace uking::action
