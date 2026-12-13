#pragma once

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actFootRotationRideInfo.h"

namespace uking::act {

/// Concrete player actor. Only the members needed by already decompiled code are declared.
class Player : public PlayerBase {
public:
    /// The player's ride information. Only the parts needed by already decompiled code are
    /// declared.
    class RideInfo : public FootRotationRideInfo {
        SEAD_RTTI_OVERRIDE(RideInfo, FootRotationRideInfo)
    public:
    };

    void initResidentActors();

    /// Plays the animation sequence @a name, blending in over @a blend.
    /// When @a force is false the sequence is only played if it is not already the current one.
    void switchToAnimSequenceMaybe(const char* name, bool force, f32 blend);
};

}  // namespace uking::act
