#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A pool that holds the links and state of a group of actors created together.
struct ActorPool {
    u32 mCount = 0;            // 0x00
    void* mEntries = nullptr;  // 0x08
};
KSYS_CHECK_SIZE_NX150(ActorPool, 0x10);

/// Frees every actor entry of @a pool and releases the pool's storage.
void deleteActorPool(ActorPool* pool);

}  // namespace uking::act
