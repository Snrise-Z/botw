#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// A sound shielding area registered in the sound system.
///
/// Areas are keyed by the hash id of the map object they were placed from. They accumulate the
/// actors and links that are located inside them so that the sound system can shield sounds that
/// cross the area's boundary.
class SoundShieldingArea {
public:
    /// @return whether the area is currently active.
    bool isActive() const;
    /// Marks the area as activated and starts tracking the actors inside it.
    void activate();

    // 0x00: area bookkeeping (list of actors and links); not accessed by this action.
    u8 _0[0x440];
    // 0x440: fade level applied to the sounds that cross the area.
    f32 mFadeLevel{};
    // 0x444: unknown.
    u8 _444[0x4c];
    // 0x490: whether the sounds crossing the area should be shielded.
    bool mEnabled{};
    // 0x491: whether the area has been activated.
    bool mActivated{};
    // 0x492: unknown.
    u8 _492[0x498 - 0x492];
};
KSYS_CHECK_SIZE_NX150(SoundShieldingArea, 0x498);

}  // namespace ksys::snd
