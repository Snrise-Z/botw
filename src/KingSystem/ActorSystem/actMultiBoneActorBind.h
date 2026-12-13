#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actMultiBoneActorBindEntry.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Binds up to a fixed number of bones; the entries may be provided externally.
class MultiBoneActorBind : public ActorBind {
    SEAD_RTTI_OVERRIDE(MultiBoneActorBind, ActorBind)
public:
    MultiBoneActorBind(s32 numEntries, MultiBoneActorBindEntry* entries);
    virtual ~MultiBoneActorBind();

protected:
    /* 0x28 */ s32 mCount = 0;
    /// The entries to bind. The subclasses below point this at their embedded
    /// storage and clear it on destruction so it is not deleted here.
    /* 0x30 */ MultiBoneActorBindEntry* mEntries = nullptr;
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBind, 0x38);

}  // namespace ksys::act

// Keep the fixed-size subclasses available to users of this header.
#include "KingSystem/ActorSystem/actMultiBoneActorBind12.h"
#include "KingSystem/ActorSystem/actMultiBoneActorBind16.h"
#include "KingSystem/ActorSystem/actMultiBoneActorBind20.h"
#include "KingSystem/ActorSystem/actMultiBoneActorBind36.h"
