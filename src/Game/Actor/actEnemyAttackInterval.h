#pragma once

#include <basis/seadTypes.h>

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

}  // namespace uking::act
