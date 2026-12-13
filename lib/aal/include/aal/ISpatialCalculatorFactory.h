#pragma once

namespace sead {
class Heap;
}

namespace aal {

class SpatialCalculator;

/// Factory that creates and destroys the spatial calculators used by a sound system.
class ISpatialCalculatorFactory {
public:
    virtual ~ISpatialCalculatorFactory() = default;

    virtual SpatialCalculator* create(sead::Heap* heap) = 0;
    virtual void destroy(SpatialCalculator* calc) = 0;
};

}  // namespace aal
