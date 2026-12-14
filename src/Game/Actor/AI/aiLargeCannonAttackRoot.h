#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LargeCannonAttackRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LargeCannonAttackRoot, ksys::act::ai::Ai)
public:
    explicit LargeCannonAttackRoot(const InitArg& arg);
    ~LargeCannonAttackRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    /// Changes to the "ビーム攻撃" (beam attack) child.
    virtual void changeToBeamAttack();

protected:
    // static_param at offset 0x38
    const float* mAttackWaitTime_s{};
    // 0x40
    f32 mWaitTimer{};
};
KSYS_CHECK_SIZE_NX150(LargeCannonAttackRoot, 0x48);

}  // namespace uking::ai
