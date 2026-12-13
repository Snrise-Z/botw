#pragma once

#include <prim/seadRuntimeTypeInfo.h>

namespace sead {
class Heap;
}

namespace aal {

/// Spatial calculator attached to a sound source. Only the members and methods used by
/// decompiled code are modelled.
class SpatialCalculator {
    SEAD_RTTI_BASE(SpatialCalculator)
public:
    virtual ~SpatialCalculator() = default;

    void detachShape(bool);
};

/// Factory that creates and destroys the spatial calculators used by a sound system.
class ISpatialCalculatorFactory {
public:
    virtual ~ISpatialCalculatorFactory() = default;

    virtual SpatialCalculator* create(sead::Heap* heap) = 0;
    virtual void destroy(SpatialCalculator* calc) = 0;
};

}  // namespace aal
