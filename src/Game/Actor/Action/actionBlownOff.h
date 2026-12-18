#pragma once

#include "Game/Actor/Action/actionRagdoll.h"
#include "Game/Actor/Damage/actDefenselessDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BlownOff : public Ragdoll {
    SEAD_RTTI_OVERRIDE(BlownOff, Ragdoll)
public:
    explicit BlownOff(const InitArg& arg);
    ~BlownOff() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x118
    const int* mAddTime_s{};
    // static_param at offset 0x120
    const float* mLifeReflexRatio_s{};
    // static_param at offset 0x128
    const float* mImpulseRatio_s{};
    // 0x130: callback that makes the actor defenceless while it is being blown off
    uking::act::DefenselessDamageCallback mDefenselessDamageCallback;
    // 0x158: time limit of the blow off reaction, as returned by getTime()
    s32 mTime{};
    // 0x15c: set on enter and cleared by the first calc_, which skips the defenceless check
    bool mIsSkipCalcOnce = true;
    // 0x15d: set once the "Down" XLink effect has been emitted; used by PriestBossBlownOff
    bool mIsDownXLinkEmitted;
};

}  // namespace uking::action
