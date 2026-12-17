#pragma once

#include "Game/Actor/Action/actionTurnBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class OnCliffTurn : public TurnBase {
    SEAD_RTTI_OVERRIDE(OnCliffTurn, TurnBase)
public:
    explicit OnCliffTurn(const InitArg& arg);
    ~OnCliffTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void applyPosReduceRatio(f32 ratio) override;
    void getUpDir(sead::Vector3f* out) override;
    void getFrontDir(sead::Vector3f* out) override;
    void adjustTargetDir(sead::Vector3f* target) override;

    // static_param at offset 0x90
    sead::SafeString mASName_s{};
    // 0xa0: motion state saved in enter_() and restored in leave_()
    u32 mPrevState{};
};

}  // namespace uking::action
