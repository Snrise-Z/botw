#include "aal/SpatialCalculatorFactory.h"

#include <new>

#include <basis/seadNew.h>

#include "aal/SpatialCalculator.h"

namespace aal {

KSYS_VISIBILITY_HIDDEN SpatialCalculatorFactory sDefaultSpatialCalculatorFactory;

SpatialCalculator* SpatialCalculatorFactory::create(sead::Heap* heap) {
    return new (heap, 8) SpatialCalculator();
}

void SpatialCalculatorFactory::destroy(SpatialCalculator* calc) {
    delete calc;
}

}  // namespace aal
