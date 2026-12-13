#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace uking {

/// Describes the stage that is being loaded and owns the data needed to run it.
class StageBinder {
    SEAD_RTTI_BASE(StageBinder)

public:
    virtual ~StageBinder() = default;
};

}  // namespace uking
