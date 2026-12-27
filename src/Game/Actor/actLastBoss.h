#pragma once

#include <prim/seadBitFlag.h>

#include "Game/Actor/Damage/actLastBossDamageStatus.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Event/evtResidentEvent.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The final boss, Calamity Ganon ("Enemy_Ganon").
class LastBoss : public Enemy {
    SEAD_RTTI_OVERRIDE(LastBoss, Enemy)
public:
    /// The damage callback installed on the boss's damage manager.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        explicit DamageCallback(LastBoss* actor) : mActor(actor) {}

        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        /* 0x28 */ LastBoss* mActor;
        /// Reaction flags: bit 0 is the "guard just" flag, bit 4 disables the barrier,
        /// bit 6 is cleared when slow time ends.
        /* 0x30 */ u16 mFlags = 0;
        /* 0x32 */ u16 _32 = 0;
        /* 0x34 */ u32 mField34 = 0;
        /* 0x38 */ u32 mField38 = 0;
        /* 0x3c */ u32 mField3c = 0;
        /* 0x40 */ u32 mField40 = 0;
        /* 0x44 */ u32 mField44 = 0;
        /* 0x48 */ u32 mField48 = 0;
        /* 0x4c */ u32 mField4c = 0;
    };
    KSYS_CHECK_SIZE_NX150(DamageCallback, 0x50);

    explicit LastBoss(const CreateArg& arg);
    ~LastBoss() override;

    static LastBoss* construct(const CreateArg& arg, sead::Heap* heap);

    void enterCalcSetup() override;
    void onEnterCalcInit() override;
    void forwardEventJoinRequest(void* request) override;
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;
    void postCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;
    LastBossDamageStatus* createDamageStatus(sead::Heap* heap) override;

    /// Returns false: the boss never blocks with a shield.
    bool isGuard() override;
    /// Returns whether the boss just parried.
    bool isGuardJust() override;
    void setGuardJust(bool enabled) {
        if (enabled)
            mDamageCallback.mFlags |= 1;
        else
            mDamageCallback.mFlags &= ~1;
    }

    /// Returns whether the boss's life is at or below @a ratio of its maximum life.
    bool isLifeAtOrBelowMaxRatio(f32 ratio);
    /// Returns whether @a life is at or below @a ratio of the boss's maximum life.
    bool isGivenLifeAtOrBelowMaxRatio(f32 ratio, s32 life);

    bool isDistSqFromHomePosAtLeast(f32 distance_sq) const;

    /// Carries out the transition to the second half of the fight; @a ratio is the life ratio
    /// below which the transition may happen and the strings are the aura event names.
    bool transitionToSecondHalf(f32 ratio, const sead::SafeString& event_a,
                                const sead::SafeString& event_b, const sead::SafeString& event_c,
                                const sead::SafeString& event_d);
    bool transitionToSecondHalf_(f32 ratio);

    /// Stops the electric shock effect if the boss's damage status is a LastBossDamageStatus.
    void stunEnd();
    /// Disables further electric shock damage on the boss.
    void disableElectricShockDamage();

    void onGerudoHeroElectricShock() {
        if ((mDamageCallback.mFlags & 0x10) || mStateFlags.isOnBit(10))
            return;
        if (mStateFlags.isOnBit(3))
            mStateFlags.setBit(18);
        else
            mDamageCallback.mFlags |= 0x300;
    }

    void unloadResidentEventsA();
    void unloadResidentEventsB();
    void loadAuraResidentEventsIfNeeded(const sead::SafeString& event_a,
                                        const sead::SafeString& event_b,
                                        const sead::SafeString& event_c,
                                        const sead::SafeString& event_d);
    /// Loads and plays the HyruleCastle/GanonDead and Demo145_0 events once the boss is dead.
    void callHyruleCastleGanonDeadAndDemo145DemosIfDead();

    /// Ends the boss's slow time; @a fade selects whether the slowdown fade effect is played.
    void endSlowTime(bool fade);

    /// Plays the barrier "on" animation on the boss's AS list if it is not already playing.
    void playBarrierOnAS();
    /// Keeps the barrier animation in sync with the slow time state.
    void update();

private:
    /// The remaining Enemy members between 0x14c8 and 0x14e4 are not modelled yet.
    /* 0x14c8 */ u8 _14c8[0x1c];

public:
    /// The state of the Ganon battle, used by the `GanonBattleRoot` AI to pick its child.
    enum class BattleState : s32 {
        /// The boss is on the floor of the arena.
        Floor = 0,
        /// The boss is clinging to the arena wall.
        Wall = 1,
        /// The boss is moving between the floor and the wall.
        Transition = 2,
    };
    /* 0x14e4 */ BattleState mBattleState{};

    /// State flags used by the `LastBoss` AI: bit 0 is set once the fight has moved on to its
    /// second half, bit 1 enables the beam attack, bit 13 is set by the shock wave attack.
    /* 0x14e8 */ sead::BitFlag32 mStateFlags;

private:
    /* 0x14ec */ u8 _14ec[0x0c];

    /* 0x14f8 */ DamageCallback mDamageCallback;
    /* 0x1548 */ ksys::evt::ResidentEvent mAuraEventB;
    /* 0x1718 */ ksys::evt::ResidentEvent mAuraEventC;
    /* 0x18e8 */ ksys::evt::ResidentEvent mAuraEventD;
    /* 0x1ab8 */ ksys::evt::ResidentEvent mGanonDeadEvent;
    /* 0x1c88 */ ksys::evt::ResidentEvent mDemo145Event;
};
KSYS_CHECK_SIZE_NX150(LastBoss, 0x1e58);

}  // namespace uking::act
