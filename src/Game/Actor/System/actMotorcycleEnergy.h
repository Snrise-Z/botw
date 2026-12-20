#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// The five carried-item hashes that feed the motorcycle energy calculation together with the
/// energy they produce.
struct MotorcycleEnergy {
    u32 item_hashes[5];  // 0x00
    f32 energy = 0;      // 0x14
};
KSYS_CHECK_SIZE_NX150(MotorcycleEnergy, 0x18);

}  // namespace uking
