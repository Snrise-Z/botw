#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProc;
}

namespace uking::act {

/// An enemy that counts towards the noticing limit. The entries of a list are sorted by
/// distance, closest first.
struct EnemyNoticeLimitEntry {
    /* 0x00 */ ksys::act::BaseProcLink mLink;
    /// Distance between the enemy and its target.
    /* 0x10 */ f32 mDistance = 0.0f;
    /// Whether the enemy was inside the camera frustum the last time the list was updated.
    /* 0x14 */ bool mInFrustum = false;
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeLimitEntry, 0x18);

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

/// Returns whether @a actor is in @a list.
bool isInEnemyNoticeLimitList(EnemyNoticeLimitList* list, ksys::act::BaseProc* actor);

/// Removes @a actor from @a list.
void removeFromEnemyNoticeLimitList(EnemyNoticeLimitList* list, ksys::act::BaseProc* actor);

}  // namespace uking::act
