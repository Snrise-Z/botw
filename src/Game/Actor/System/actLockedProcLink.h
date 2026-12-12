#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A BaseProcLink that can be safely read from another thread thanks to an associated spin lock.
struct LockedProcLink {
    /* 0x00 */ ksys::act::BaseProcLink mLink;
    /* 0x10 */ SpinLock mLock;
};
KSYS_CHECK_SIZE_NX150(LockedProcLink, 0x18);

/// Initialises a LockedProcLink in place.
void constructLockedProcLink(LockedProcLink* link);

/// Copies the link stored in @a src into @a dst while holding @a src's lock.
void copyLockedProcLink(const LockedProcLink& src, ksys::act::BaseProcLink& dst);

}  // namespace uking::act
