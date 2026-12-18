#pragma once

#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The animation-driven speeds of every gear (gear 1 to 4) of one animal move type, as stored in
/// the "AnimalUnitSpeed" resource.
struct AnimalGearSpeed {
    /// One pair of speeds per gear, starting at gear 1. The first value is the speed the gear's
    /// animation drives; the AI scales its movement ranges with it.
    sead::Vector2f mGears[4];  // 0x00
};
KSYS_CHECK_SIZE_NX150(AnimalGearSpeed, 0x20);

}  // namespace uking::act
