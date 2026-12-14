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
    /// Flags describing the state of the hook (zero-initialized by the constructor).
    u32 mFlags{};  // 0x08
    /// The controller the hook is attached to; no decompiled code reads it yet.
    void* mController{};  // 0x10
};
KSYS_CHECK_SIZE_NX150(PlayerControllerHookMaybe, 0x18);

}  // namespace uking
