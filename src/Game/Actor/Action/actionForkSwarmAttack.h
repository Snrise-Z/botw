#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkSwarmAttack : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkSwarmAttack, ksys::act::ai::Action)
public:
    explicit ForkSwarmAttack(const InitArg& arg);
    ~ForkSwarmAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mAttackIntensity_s{};
    // static_param at offset 0x28
    const bool* mIsAttackOnce_s{};
    /// Set once the attack rigid bodies have been removed because the attack hit the player; only
    /// the first hit removes them when the attack is a one-shot attack.
    /* 0x30 */ bool mIsAttackRigidBodyRemoved{};
};
KSYS_CHECK_SIZE_NX150(ForkSwarmAttack, 0x38);

}  // namespace uking::action
