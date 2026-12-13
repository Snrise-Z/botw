#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Hook attached to the player that lets other systems intercept controller input.
class PlayerControllerHookMaybe {
    SEAD_RTTI_BASE(PlayerControllerHookMaybe)
public:
    PlayerControllerHookMaybe();
    virtual ~PlayerControllerHookMaybe();

private:
    /* 0x08 */ u32 _8{};
    /* 0x10 */ void* _10{};
};
KSYS_CHECK_SIZE_NX150(PlayerControllerHookMaybe, 0x18);

}  // namespace uking
