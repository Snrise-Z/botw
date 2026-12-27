#include "Game/Actor/actAnimalSupportNormalCalculator.h"

#include <cmath>

namespace uking::act {

AnimalSupportNormalCalculator::AnimalSupportNormalCalculator(
    ksys::phys::CharacterController* controller)
    : mController(controller), mPosteriorLimbOffset(NAN, NAN, NAN) {}

}  // namespace uking::act
