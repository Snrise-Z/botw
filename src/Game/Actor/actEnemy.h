#pragma once

#include <prim/seadBitFlag.h>
#include <thread/seadAtomic.h>
#include "Game/Actor/actEnemyAttackInterval.h"
#include "Game/Actor/actTargetInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class DamageStatus;

class Enemy : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(Enemy, ksys::act::Actor)
public:
    explicit Enemy(const CreateArg& arg);

    static bool testEnemyFlagsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, int flags);

    /// Runs the setup that has to happen when the enemy's calc starts (for example binding its
    /// cloth reaction unit).
    virtual void enterCalcSetup();
    /// Called before the enemy's calc begins; @a setter overrides the delta timing.
    virtual void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter);
    /// Called after the enemy's calc begins; @a setter overrides the delta timing.
    virtual void postCalcBegin(ksys::VFR::ScopedDeltaSetter* setter);

    /// Forwards an event join request to the actors linked to this enemy.
    virtual void forwardEventJoinRequest(void* request);

    /// Returns whether the enemy is currently blocking with its shield.
    virtual bool isGuard();
    /// Returns whether the enemy just blocked an attack (a parry).
    virtual bool isGuardJust();

    /// Creates the enemy's damage status object on @a heap.
    virtual DamageStatus* createDamageStatus(sead::Heap* heap);
    /// Returns the enemy's damage status object, or null if it has none.
    virtual DamageStatus* getDamageStatus();

    /// Returns the enemy's parts actor list.
    /// final so that accesses through a concrete Enemy are devirtualized, as in the original.
    ksys::act::ActorParts* getPartsActorList() final override { return &mPartsActorList; }

    TargetInfo& getTargetInfo() { return mTargetInfo; }
    const TargetInfo& getTargetInfo() const { return mTargetInfo; }

private:
    /* 0x840 */ u8 _840[0x408];
    /* 0xc48 */ TargetInfo mTargetInfo;
    /* 0xce8 */ u8 _ce8[0xe08 - 0xce8];

public:
    /// Link to the actor the enemy is currently interested in, used together with the target
    /// info to pick which actor to react to.
    /* 0xe08 */ ksys::act::BaseProcLink mInterestTargetLink;

    /// Transform of the actor linked by mInterestTargetLink.
    /* 0xe18 */ sead::Matrix34f mInterestTargetMtx;

private:
    /* 0xe48 */ u8 _e48[0xe68 - 0xe48];

public:
    /// Time during which the enemy is not allowed to start an attack.
    /* 0xe68 */ ksys::Timer mGlobalNoAtkTimer;

private:
    /* 0xe74 */ u8 _e74[0xe84 - 0xe74];

public:
    /// State flags describing how the interest target was acquired.
    /* 0xe84 */ sead::BitFlag32 mInterestTargetFlags;

private:
    /* 0xe88 */ u8 _e88[0xf28 - 0xe88];

public:
    /// The attack interval category the enemy last picked, used to keep consecutive attacks
    /// varied.
    /* 0xf28 */ EnemyAttackInterval mAttackInterval;

private:
    /* 0xf38 */ u8 _f38[0x1128 - 0xf38];
    /* 0x1128 */ ksys::act::ActorParts mPartsActorList;
    /* 0x1140 */ u8 _1140[0x14c8 - 0x1140];

public:
    /// Zeroed by the LastBoss constructor and never read by any decompiled function.
    /* 0x14c8 */ u64 mField14c8;
    /* 0x14d0 */ u32 mField14d0;
    /* 0x14d4 */ u32 _14d4;

    /// The mode the Guardian enemies are currently in. Switched by Guardian::setMode and read by
    /// the Guardian actions. mModeTimer is reset whenever the mode changes.
    s32 mMode;       // 0x14d8
    f32 mModeTimer;  // 0x14dc

    /* 0x14e0 */ u32 _14e0;
    /// Second-half phase the LastBoss is in; selects which aura event is played.
    /* 0x14e4 */ u32 mSecondHalfPhase;
    /// State flags used by the `LastBoss` AI: bit 0 is set once the fight has moved on to its
    /// second half, bit 1 enables the beam attack.
    /* 0x14e8 */ sead::BitFlag32 mStateFlags;
    /// Serialises slow-time teardown; held while endSlowTime() is running.
    /* 0x14ec */ sead::Atomic<u32> mSlowTimeLock;
    /// Reset to 100.0 by the LastBoss's calc setup.
    /* 0x14f0 */ f32 mField14f0;
    /* 0x14f4 */ u32 _14f4;
};
KSYS_CHECK_SIZE_NX150(Enemy, 0x14f8);

}  // namespace uking::act
