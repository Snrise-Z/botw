#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::act {
class DamageManagerBase;
}

namespace uking::ai {

class EnemyDefaultReaction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyDefaultReaction, ksys::act::ai::Ai)
public:
    explicit EnemyDefaultReaction(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

    /// Checks whether the damage reaction child that is currently running still accepts the damage
    /// described by @a damage_mgr.
    /// The body (0x71003871f0) has not been decompiled yet; only its signature is known.
    virtual bool handleDamageInCurrentState(uking::act::DamageManagerBase* damage_mgr,
                                            s32 damage_type);
    /// Changes to the reaction child that matches the damage described by @a damage_mgr.
    /// @a damage_type is the damage type and @a is_silent_kill the result of the damage flag
    /// check that changeToDeadOrDamageReaction performs.
    /// The body (0x7100387c6c) has not been decompiled yet; only its signature is known.
    virtual void changeToDamageReaction(uking::act::DamageManagerBase* damage_mgr, s32 damage_type,
                                        bool is_silent_kill,
                                        ksys::act::ai::InlineParamPack* params);
    /// Handles damage that does not cause a flinch reaction. Returns whether the override took
    /// care of it; the default implementation returns false.
    /// The body (0x71002fbfc8) has not been decompiled yet; only its signature is known.
    virtual bool handleDamageWithoutFlinch(s32 damage_type);
    /// Returns whether the enemy is dead.
    /// The body (0x7100387fa4) has not been decompiled yet; only its signature is known.
    virtual bool isDead();
    /// Returns whether the enemy should die.
    /// The body (0x7100387fe4) has not been decompiled yet; only its signature is known.
    virtual bool shouldDie();

protected:
    // static_param at offset 0x38
    const int* mJustGuardTimesMin_s{};
    // static_param at offset 0x40
    const int* mJustGuardTimesMax_s{};
    // static_param at offset 0x48
    const int* mSmallDamageCancelTimes_s{};
    // static_param at offset 0x50
    const bool* mInComboSmallDamageNoCancel_s{};
    // 0x58: naming debt -- state used by the reaction handling that has not been decompiled yet
    // (handleDamageInCurrentState and changeToDamageReaction).
    u8 _58[0x10];
};
KSYS_CHECK_SIZE_NX150(EnemyDefaultReaction, 0x68);

}  // namespace uking::ai
