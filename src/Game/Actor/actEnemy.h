#pragma once

#include <prim/seadBitFlag.h>
#include "Game/Actor/actTargetInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

class Enemy;

/// Keeps track of the attack interval category (short, middle or long) an enemy last picked.
/// The back-reference to the owning enemy lets getRandomAttackInterval look up the enemy's
/// AttackInterval parameters.
struct EnemyAttackInterval {
    /* 0x00 */ Enemy* owner{};
    /* 0x08 */ s32 intervalType{};
    /* 0x0c */ u8 _c[4];
};

/// Picks a random attack interval for @a interval's owner, scaled by @a intensity.
/// The body (0x7100001aa4) has not been decompiled yet; only its signature is known.
s32 getRandomAttackInterval(f32 intensity, EnemyAttackInterval* interval);

class Enemy : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(Enemy, ksys::act::Actor)
public:
    static bool testEnemyFlagsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, int flags);

    /// Returns the enemy's parts actor list.
    ksys::act::ActorParts& getPartsActorList() { return mPartsActorList; }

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
    /* 0xe84 */ sead::BitFlag8 mInterestTargetFlags;

private:
    /* 0xe85 */ u8 _e85[0xf28 - 0xe85];

public:
    /// The attack interval category the enemy last picked, used to keep consecutive attacks
    /// varied.
    /* 0xf28 */ EnemyAttackInterval mAttackInterval;

private:
    /* 0xf38 */ u8 _f38[0x1128 - 0xf38];
    /* 0x1128 */ ksys::act::ActorParts mPartsActorList;
    /* 0x1140 */ u8 _1140[0x14e8 - 0x1140];

public:
    /// State flags used by the `LastBoss` AI: bit 0 is set once the fight has moved on to its
    /// second half, bit 1 enables the beam attack.
    /* 0x14e8 */ sead::BitFlag32 mStateFlags;

private:
    /* 0x14ec */ u8 _14ec[0x14f8 - 0x14ec];
};

}  // namespace uking::act
