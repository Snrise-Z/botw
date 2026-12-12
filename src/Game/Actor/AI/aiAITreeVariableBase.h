#pragma once

#include <prim/seadRuntimeTypeInfo.h>

namespace uking {

/// Base class for the objects that are stored as AI tree variables.
class AITreeVariableBase {
    SEAD_RTTI_BASE(AITreeVariableBase)
public:
    AITreeVariableBase() = default;
    virtual ~AITreeVariableBase() = default;

    AITreeVariableBase& operator=(const AITreeVariableBase&) = default;
};

}  // namespace uking
