#pragma once

#include <prim/seadStorageFor.h>

#include "Game/Actor/System/actRegistedActorEntry.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Initialises the links of a 32-element RegistedActorEntry array.
void constructProcLinkArray32(RegistedActorEntry* entries);
/// Releases the links of a 32-element RegistedActorEntry array.
void destroyProcLinkArray32(RegistedActorEntry* entries);

/// A fixed-size array of registered actors. The entries are held in raw storage because their
/// links are initialised in place by constructProcLinkArray32() instead of being constructed
/// implicitly.
class RegistedActorLinks {
public:
    RegistedActorLinks() { constructProcLinkArray32(entries()); }
    ~RegistedActorLinks() { destroyProcLinkArray32(entries()); }

    RegistedActorEntry& operator[](s32 i) { return entries()[i]; }
    const RegistedActorEntry& operator[](s32 i) const { return entries()[i]; }

private:
    RegistedActorEntry* entries() { return *mStorage.data(); }
    const RegistedActorEntry* entries() const { return *mStorage.data(); }

    sead::StorageFor<RegistedActorEntry[0x20]> mStorage;
};
KSYS_CHECK_SIZE_NX150(RegistedActorLinks, 0x300);

}  // namespace uking::act
