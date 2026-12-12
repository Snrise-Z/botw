#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Base class for the values that can be stored in an AI tree variable.
class AITreeVariableBase {
    SEAD_RTTI_BASE(AITreeVariableBase)
public:
    virtual ~AITreeVariableBase() = default;
};
KSYS_CHECK_SIZE_NX150(AITreeVariableBase, 0x8);

}  // namespace uking
