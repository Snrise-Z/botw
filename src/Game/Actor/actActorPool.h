#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::act {

/// One entry of an actor pool: the link to the actor, the time and matrix the actor was placed at
/// and the state of the entry.
class ActorPoolEntry {
public:
    /// 0 while the entry is unused, 1 once it has been placed at a matrix and 2 once its actor is
    /// asleep at that matrix.
    enum class State : u32 {
        Free = 0,
        Placed = 1,
        Sleeping = 2,
    };

    /* 0x00 */ ksys::act::BaseProcLink mLink;
    /* 0x10 */ f32 mRestDistTime;
    /* 0x14 */ sead::Matrix34f mMatrix;
    /* 0x44 */ u32 mState;
};
KSYS_CHECK_SIZE_NX150(ActorPoolEntry, 0x48);

/// A pool that holds the links and state of a group of actors created together.
struct ActorPool {
    u32 mCount = 0;                      // 0x00
    ActorPoolEntry* mEntries = nullptr;  // 0x08
};
KSYS_CHECK_SIZE_NX150(ActorPool, 0x10);

/// Creates @a max_num actors named @a name and stores them in @a pool.
bool createActorPool(ActorPool* pool, sead::Heap* heap, const char* name, s32 max_num);

/// Clears the placement time and the state of @a entry so that it can be used again.
void resetActorPoolEntry(ActorPoolEntry* entry);

/// Places the best matching entry of @a pool at @a mtx and gives it @a rest_dist_time.
/// Returns the index of the entry that was placed, or -1.
s32 placeActorPoolEntryAtMtx(ActorPool* pool, const sead::Matrix34f& mtx, s32 rest_dist_time);

/// Applies the matrix and the remaining time of every placed entry of @a pool.
void updateActorPoolEntry(ActorPoolEntry* entry);

/// Updates every placed entry of @a pool.
void updateSleepingActorPlacementEntriesMaybe(ActorPool* pool);

/// Frees every actor entry of @a pool and releases the pool's storage.
void deleteActorPool(ActorPool* pool);

}  // namespace uking::act
