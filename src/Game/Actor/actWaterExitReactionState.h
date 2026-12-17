#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Tracks the progress of the reaction that plays when an actor leaves the water.
class WaterExitReactionState {
public:
    WaterExitReactionState();

    /// The normalised progress of the reaction; -1 while the reaction is not active.
    /* 0x00 */ f32 mProgress;
    /// The progress at which the water exit reaction is considered to have played.
    /* 0x04 */ f32 mThreshold;
};
KSYS_CHECK_SIZE_NX150(WaterExitReactionState, 0x08);

}  // namespace uking::act
