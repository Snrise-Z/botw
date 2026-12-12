#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"

namespace ksys::act {

/// Owns the sources perceived by one of an actor's awareness senses (sight, hearing, ...).
/// Only the source pool is modelled so far.
class AwarenessSensor {
    SEAD_RTTI_BASE(AwarenessSensor)

public:
    AwarenessSourcePool& getSourcePool() { return mSourcePool; }
    const AwarenessSourcePool& getSourcePool() const { return mSourcePool; }

private:
    /* 0x08 */ AwarenessSourcePool mSourcePool;
};

}  // namespace ksys::act
