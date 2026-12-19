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
    /// Stores @a proc in the first slot that is not in use.
    /// @return whether a slot was free.
    bool acquireFreeSlot(ksys::act::BaseProc* proc);
    /// Clears the slot that refers to @a proc.
    void releaseActor(ksys::act::BaseProc* actor);
    /// Returns whether the nearest actor of the four is the player.
    bool isNearestLinkedActorToPlayer() const;

    // 0x00
    ksys::act::BaseProcLink mLinks[4];
    // 0x40
    sead::ReadWriteLock mLock;
    /// Index of the nearest of the four actors, or -1 if there is none.
    // 0xf8
    s32 mNearestIdx{-1};
    // 0xfc
    u8 _fc[4];
};
KSYS_CHECK_SIZE_NX150(DamageInfoProcLinks4, 0x100);

}  // namespace uking::act
