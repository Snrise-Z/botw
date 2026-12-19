#pragma once

#include <basis/seadTypes.h>
#include <thread/seadReadWriteLock.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProc;
}

namespace uking::act {

/// Four links to the actors that are tracked as the nearest ones to the player, and the index of
/// the nearest of them. All accesses are protected by a read-write lock.
class DamageInfoProcLinks4 {
public:
    // 0x00
    ksys::act::BaseProcLink mLinks[4];
    // 0x40
    sead::ReadWriteLock mLock;
    /// Index of the nearest of the four actors, or -1 if there is none.
    // 0xf8
    s32 mNearestIdx;
    // 0xfc
    u8 _fc[4];
};
KSYS_CHECK_SIZE_NX150(DamageInfoProcLinks4, 0x100);

/// Stores @a proc in the first slot of @a links that is not in use.
/// @return whether a slot was free.
/// The body (0x7100674a94) has not been decompiled yet; only its signature is known.
bool damageInfoProcLinks4_acquireFreeSlot(DamageInfoProcLinks4* links, ksys::act::BaseProc* proc);

/// Clears the slot of @a links that refers to @a actor.
/// The body (0x7100674b30) has not been decompiled yet; only its signature is known.
void damageInfoProcLinks4_releaseActor(DamageInfoProcLinks4* links, ksys::act::BaseProc* actor);

/// Returns whether the nearest of the four actors linked by @a links is @a actor.
/// The body (0x7100674bc0) has not been decompiled yet; only its signature is known.
bool isNearestLinkedActorToPlayer(DamageInfoProcLinks4* links, ksys::act::BaseProc* actor);

}  // namespace uking::act
