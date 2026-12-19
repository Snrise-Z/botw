#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Extra stamina that the next gauge update adds to the extra stamina gauge.
struct PendingExtraEnergy {
    bool mPending;  // 0x00
    f32 mEnergy;    // 0x04
};
KSYS_CHECK_SIZE_NX150(PendingExtraEnergy, 8);

/// Extra stamina requested with setPendingExtraEnergy() and not yet consumed by the gauge.
KSYS_VISIBILITY_HIDDEN extern PendingExtraEnergy sPendingExtraEnergy;

}  // namespace uking::ui
