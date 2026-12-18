#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {

/// Weather-dependent state attached to an actor. Only the flag byte that the NPC AIs read is
/// modelled; the rest of the object has not been decompiled yet.
class ActorWeatherState {
public:
    u8 _0[0x10];  // 0x00

    /// Bit 3 is set while the actor is sheltered from the rain.
    u8 mFlags;  // 0x10
};

}  // namespace ksys::act
