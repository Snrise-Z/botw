#pragma once

#include <aal/ISpatialCalculatorFactory.h>

namespace sead {
class Heap;
}

namespace ksys::snd {

/// Creates the sound module's spatial calculators.
class SpatialCalculatorFactory : public aal::ISpatialCalculatorFactory {
public:
    aal::SpatialCalculator* create(sead::Heap* heap) override;
    void destroy(aal::SpatialCalculator* calc) override;
};

}  // namespace ksys::snd
