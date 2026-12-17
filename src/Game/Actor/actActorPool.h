#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include "Game/Actor/actActorPoolEntry.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::act {

/// A pool that holds the links and state of a group of actors created together.
struct ActorPool {
    u32 mCount = 0;                      // 0x00
    ActorPoolEntry* mEntries = nullptr;  // 0x08
};
KSYS_CHECK_SIZE_NX150(ActorPool, 0x10);

/// The body (0x710074431c) has not been decompiled yet; only its signature is known.
bool createActorPool(ActorPool* pool, sead::Heap* heap, const char* name, s32 max_num);

/// The body (0x7100744310) has not been decompiled yet; only its signature is known.
void resetActorPoolEntry(ActorPoolEntry* entry);

/// The body (0x71007445bc) has not been decompiled yet; only its signature is known.
s32 placeActorPoolEntryAtMtx(ActorPool* pool, const sead::Matrix34f& mtx, s32 rest_dist_time);

/// The body (0x710074456c) has not been decompiled yet; only its signature is known.
void updateSleepingActorPlacementEntriesMaybe(ActorPool* pool);

/// Frees every actor entry of @a pool and releases the pool's storage.
void deleteActorPool(ActorPool* pool);

}  // namespace uking::act
