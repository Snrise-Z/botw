#pragma once

#include "Game/Actor/actAnimalGearSpeed.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// One record of the "AnimalUnitSpeed" resource: the speeds of every animal move type of the
/// actor whose name hash is #mNameHash. RideableBase::mNumGearTypes holds the number of valid
/// entries in #mGearTypes.
struct AnimalGearSpeedRecord {
    u32 mNameHash;                  // 0x00
    AnimalGearSpeed mGearTypes[6];  // 0x04
};

}  // namespace uking::act
