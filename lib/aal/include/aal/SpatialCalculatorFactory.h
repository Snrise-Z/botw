#pragma once

#include "KingSystem/Utils/Types.h"
#include "aal/ISpatialCalculatorFactory.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class SpatialCalculator;

/// Default factory: creates ordinary spatial calculators.
class SpatialCalculatorFactory : public ISpatialCalculatorFactory {
public:
    SpatialCalculator* create(sead::Heap* heap) override;
    void destroy(SpatialCalculator* calc) override;
};

/// Factory used by a pool that was not given an explicit one.
KSYS_VISIBILITY_HIDDEN extern SpatialCalculatorFactory sDefaultSpatialCalculatorFactory;

}  // namespace aal
