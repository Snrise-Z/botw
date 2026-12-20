#pragma once

#include "Game/Actor/AI/aiEnemyRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::act {
class DamageManagerBase;
}

namespace uking::ai {

class SandwormRRoot : public EnemyRoot {
    SEAD_RTTI_OVERRIDE(SandwormRRoot, EnemyRoot)
public:
    /// The damage callback installed on the worm's damage manager.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        /// @a damage, @a impulse, @a min_damage, @a reaction_type and @a damage_type are the values
        /// of the strongest attack the worm received and @a damage_info is its damage info struct
        /// (uking::act::Struct20), which may be null.
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        /* 0x28 */ SandwormRRoot* mActor;
    };
    KSYS_CHECK_SIZE_NX150(DamageCallback, 0x30);

    explicit SandwormRRoot(const InitArg& arg);
    ~SandwormRRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Applies the worm's weakness modifiers to the damage that is about to be dealt.
    /// @a damage, @a impulse, @a min_damage, @a reaction_type and @a damage_type are the values of
    /// the attack that hit the worm, @a damage_info is its damage info struct
    /// (uking::act::Struct20) or null, and @a damage_mgr is the damage manager that reported the
    /// hit. The body (0x710055f874) has not been decompiled yet; only its signature is known.
    virtual void adjustDamage(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type,
                              u32* damage_type, u64 damage_info,
                              uking::act::DamageManagerBase* damage_mgr);

protected:
    // static_param at offset 0x1d8
    const float* mSandOffset_s{};
    // static_param at offset 0x1e0
    const float* mWeakPointDamageRate_s{};
    // static_param at offset 0x1e8
    const float* mWeakChimicalDamageRate_s{};
};

}  // namespace uking::ai
