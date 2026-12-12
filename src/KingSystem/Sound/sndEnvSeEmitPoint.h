#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// Actor that emits ambient bird/insect sounds from a fixed point in the world.
///
/// FIXME: incomplete. Only the fields used by the EnvSeEmitPoint actions are named.
class EnvSeEmitPoint : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(EnvSeEmitPoint, ksys::act::Actor)
public:
    // 0x83c
    s32 _83c{};
    // 0x840
    s32 _840{};
    // 0x844: set while the point is playing a sound.
    bool mIsPlaying{};
    // 0x845: set while the point has a valid sound handle.
    bool mHasSound{};
    // 0x848: forest density used to scale the sound playback rate.
    f32 mForestDensity{};
    // 0x84c: set once the forest density has been computed.
    bool mIsInitialized{};
    // 0x850 .. 0x860
    u8 _850[0x10]{};
};
KSYS_CHECK_SIZE_NX150(EnvSeEmitPoint, 0x860);
static_assert(offsetof(EnvSeEmitPoint, mIsPlaying) == 0x844);
static_assert(offsetof(EnvSeEmitPoint, mHasSound) == 0x845);
static_assert(offsetof(EnvSeEmitPoint, mForestDensity) == 0x848);
static_assert(offsetof(EnvSeEmitPoint, mIsInitialized) == 0x84c);

}  // namespace ksys::snd
