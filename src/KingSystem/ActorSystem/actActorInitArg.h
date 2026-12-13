#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace ksys::act {

/// Context passed to Actor::postCreateInit and filled in by parseActorParams.
struct ActorInitArg {
    /// Value `flags` is initialised to before parseActorParams may set additional bits.
    static constexpr u32 cDefaultFlags = 1;

    InstParamPack::Buffer* params;
    u32 flags;
    sead::SafeString name;
};

}  // namespace ksys::act
