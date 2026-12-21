#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class GuardianMini2ndBattleAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GuardianMini2ndBattleAttack, ksys::act::ai::Ai)
public:
    /// Damage callback that the battle attack registers for damage event 4.
    class DamageCallbackA : public ksys::act::DamageCallback {
    public:
        explicit DamageCallbackA(GuardianMini2ndBattleAttack* owner) : mOwner(owner) {}

        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x28
        GuardianMini2ndBattleAttack* mOwner{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallbackA, 0x30);

    /// Damage callback that the battle attack registers for damage event 5.
    class DamageCallbackB : public ksys::act::DamageCallback {
    public:
        explicit DamageCallbackB(GuardianMini2ndBattleAttack* owner) : mOwner(owner) {}

        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x28
        GuardianMini2ndBattleAttack* mOwner{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallbackB, 0x30);

    explicit GuardianMini2ndBattleAttack(const InitArg& arg);
    ~GuardianMini2ndBattleAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Creates the actor named by the AscendingCurrentName static parameter and links it.
    void createLinkedActor();
    /// Registers the damage callbacks and switches to the battle sign child.
    void setupDamageCallbacksAndChangeToBattleSignChild();

    // static_param at offset 0x38
    sead::SafeString mAscendingCurrentName_s{};
    // static_param at offset 0x48
    const int* mAscendingCurrentTime_s{};
    // aitree_variable at offset 0x50
    int* mGuardianMiniChanceTimeState_a{};
    /// The actor's home position; the vertical component is replaced with the actor's current
    /// height when changing to the battle sign child.
    // 0x58
    sead::Vector3f mHomePos{0, 0, 0};
    /// The actor created by createLinkedActor; it is deleted when this AI is destroyed.
    // 0x68
    ksys::act::BaseProcLink mAscendingCurrentLink;
    /// Counts down the time spent in the battle attack child.
    // 0x78
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
    // DamageCallbackA registered with event id 4
    // 0x88
    DamageCallbackA mDamageCallbackA;
    // DamageCallbackB registered with event id 5
    // 0xb8
    DamageCallbackB mDamageCallbackB;
};
KSYS_CHECK_SIZE_NX150(GuardianMini2ndBattleAttack, 0xe8);

}  // namespace uking::ai
