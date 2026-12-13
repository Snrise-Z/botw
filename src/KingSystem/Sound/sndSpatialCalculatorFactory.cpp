#include "KingSystem/Sound/sndSpatialCalculatorFactory.h"

#include <aal/SpatialCalculator.h>

namespace ksys::snd {

void SpatialCalculatorFactory::destroy(aal::SpatialCalculator* calc) {
    delete calc;
}

}  // namespace ksys::snd
