#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Tracks the progress of the reaction that plays when an actor leaves the water.
class WaterExitReactionState {
public:
    WaterExitReactionState();
    ~WaterExitReactionState();

    /// The normalised progress of the reaction; -1 while the reaction is not active.
    /* 0x00 */ f32 mProgress;
    /// The progress at which the water exit reaction is considered to have played.
    /* 0x04 */ f32 mThreshold;
};
KSYS_CHECK_SIZE_NX150(WaterExitReactionState, 0x08);

/// Initialises @a state from the water exit reaction progress of @a actor.
/// The body (0x7100700634) has not been decompiled yet; only its signature is known.
void initWaterExitReactionState(WaterExitReactionState* state, ksys::act::Actor* actor);

/// Advances @a state and checks whether @a actor should play the water exit reaction.
/// The body (0x7100700640) has not been decompiled yet; only its signature is known.
bool checkWaterExitReactionMaybe(WaterExitReactionState* state, ksys::act::Actor* actor);

}  // namespace uking::act
