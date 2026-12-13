#pragma once

#include <prim/seadRuntimeTypeInfo.h>

namespace aal {

/// Spatial calculator attached to a sound source. Only the members and methods used by
/// decompiled code are modelled.
class SpatialCalculator {
    SEAD_RTTI_BASE(SpatialCalculator)
public:
    virtual ~SpatialCalculator() = default;

    void detachShape(bool);
};

}  // namespace aal
