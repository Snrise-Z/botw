#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The motorcycle's bone access keys and bind data. Initialised and destroyed by
/// initMotorcycleBoneKeys()/destroyMotorcycleBoneKeys(), so its layout is not modelled here.
struct MotorcycleBoneKeys {
    /* 0x000 */ u8 mData[0x430];
};
KSYS_CHECK_SIZE_NX150(MotorcycleBoneKeys, 0x430);

/// Initialises the motorcycle's bone access keys.
void initMotorcycleBoneKeys(MotorcycleBoneKeys* keys);
/// Destroys the motorcycle's bone access keys.
void destroyMotorcycleBoneKeys(MotorcycleBoneKeys* keys);

}  // namespace uking::act
