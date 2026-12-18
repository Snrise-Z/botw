#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Checks the jump arc of a horse and computes the values that drive the jump animation.
class HorseJumpChecker {
public:
    HorseJumpChecker();

    /// Returns the name of the AS that plays the jump for the gear @a gear.
    const sead::SafeString& getJumpASName(s32 gear) const;

    /// Writes the frame range in which the jump animation of the gear @a gear starts and ends to
    /// @a range. Returns whether the range could be determined.
    bool getJumpFrameRange(f32* range, s32 gear) const;

    // 0x00: fields that have not been decompiled yet.
    u8 _0[0x18];
    /// Height of the jump.
    f32 mJumpHeight;  // 0x18
    /// Scale of the jump arc; it is negative and is derived from the actor's parameters.
    f32 mJumpArcScale;  // 0x1c
    /// Second scale of the jump arc.
    f32 mJumpArcRate;  // 0x20
    /// Speed of the jump arc; together with mJumpArcScale and mJumpArcRate it gives the duration
    /// of the jump.
    f32 mJumpSpeed;  // 0x24
    // 0x28: fields that have not been decompiled yet.
    u8 _28[0x18];
    /// The AS names that play the jump, one per gear.
    const sead::SafeString* mJumpASNames;  // 0x40
    /// The frame of the gear animation at which the jump animation starts.
    f32 mJumpStartFrame;  // 0x48
    /// Number of frames the jump animation lasts.
    f32 mJumpFrameSpan;  // 0x4c
    /// Number of frames the gear-top ramp takes.
    f32 mGearTopRampFrames;  // 0x50
    /// Smallest rate of the gear-top ramp.
    f32 mMinGearTopRampRate;  // 0x54
    /// Duration of the jump animation, in frames at 30 fps.
    f32 mJumpAnimDuration;  // 0x58
    // 0x5c: fields that have not been decompiled yet.
    u8 _5c[0xc];
};
KSYS_CHECK_SIZE_NX150(HorseJumpChecker, 0x68);

}  // namespace uking::act
