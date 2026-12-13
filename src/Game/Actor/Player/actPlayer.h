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
};

}  // namespace uking::act
