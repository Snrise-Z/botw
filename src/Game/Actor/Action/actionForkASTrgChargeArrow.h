#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkASTrgChargeArrow : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkASTrgChargeArrow, ksys::act::ai::Action)
public:
    explicit ForkASTrgChargeArrow(const InitArg& arg);
    ~ForkASTrgChargeArrow() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mWeaponIdx_s{};
    // static_param at offset 0x28
    const int* mIsEndState_s{};
    // static_param at offset 0x30
    const int* mSeqBank_s{};
    // static_param at offset 0x38
    const int* mTargetBone_s{};
    /// Set once the charge trigger event has fired, to keep requesting the charge until leave.
    /* 0x40 */ s32 mIsCharging{};
};

KSYS_CHECK_SIZE_NX150(ForkASTrgChargeArrow, 0x48);

}  // namespace uking::action
