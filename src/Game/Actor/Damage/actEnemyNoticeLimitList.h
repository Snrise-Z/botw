#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/Damage/actEnemyNoticeLimitEntry.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProc;
}  // namespace ksys::act

namespace uking::act {

/// The list of enemies that are currently within their noticing limit. Stored in DamageInfoMgr.
/// FIXME: incomplete. Only the fields used by the notice limit AI have been modelled.
struct EnemyNoticeLimitList {
    /* 0x00 */ EnemyNoticeLimitEntry mEntries[8];
    /* 0xc0 */ f32 mIntervalTimer;
    /* 0xc4 */ u8 _c4[4];
    /* 0xc8 */ s32 mNumEntriesInCalcState;
    /* 0xcc */ SpinLock mLock;
    /* 0xd0 */ u8 _d0[8];
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeLimitList, 0xd8);

/// Tries to add @a entry to @a list, dropping or rejecting entries that exceed the limit
/// @a max_num.
bool tryAddToEnemyNoticeLimitList(EnemyNoticeLimitList* list, const EnemyNoticeLimitEntry& entry,
                                  s32 max_num);

/// Returns whether the interval during which enemies are not allowed to start an attack is over.
bool isEnemyAttackPermitIntervalOver(EnemyNoticeLimitList* list, ksys::act::Actor* actor);

/// Starts the interval during which enemies are not allowed to start an attack, unless it is
/// already running; @a seconds is used as the new interval. Returns whether the interval was
/// started.
bool tryStartEnemyAttackPermitInterval(EnemyNoticeLimitList* list, ksys::act::Actor* actor,
                                       s32 seconds);

/// Returns whether @a actor is in @a list.
bool isInEnemyNoticeLimitList(EnemyNoticeLimitList* list, ksys::act::BaseProc* actor);

/// Removes @a actor from @a list.
void removeFromEnemyNoticeLimitList(EnemyNoticeLimitList* list, ksys::act::BaseProc* actor);

}  // namespace uking::act
