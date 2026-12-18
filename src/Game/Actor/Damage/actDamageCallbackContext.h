#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Passed to the damage callbacks so that they can inspect and modify the damage flags of the
/// attack being processed.
class DamageCallbackContext {
    SEAD_RTTI_BASE(DamageCallbackContext)
public:
    virtual ~DamageCallbackContext() = default;

    /* 0x08 */ u32 mDamageFlags = 0;
};
KSYS_CHECK_SIZE_NX150(DamageCallbackContext, 0x10);

}  // namespace uking::act
