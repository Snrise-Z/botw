#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class CapsuleRigidBody;
class QueryContactPointInfo;
}  // namespace ksys::phys

namespace uking::act {

/// Checks the jump arc of a horse and computes the values that drive the jump animation.
class HorseJumpChecker {
public:
    using JumpASNames = sead::SafeArray<sead::SafeString, 5>;

    HorseJumpChecker();
    ~HorseJumpChecker();
    HorseJumpChecker(const HorseJumpChecker&) = delete;
    HorseJumpChecker& operator=(const HorseJumpChecker&) = delete;

    /// Returns the name of the AS that plays the jump for the gear @a gear.
    const sead::SafeString& getJumpASName(s32 gear) const;

    /// Writes the start and end frames for @a gear. Out-of-range gears use the first entry.
    /// Returns false without writing to @a range if the table or the selected AS name is empty.
    bool getJumpFrameRange(f32* range, s32 gear) const;

    ksys::phys::CapsuleRigidBody* mCapsule{};
    ksys::phys::CapsuleRigidBody* mNarrowCapsule{};
    ksys::phys::QueryContactPointInfo* mContactPointInfo{};
    f32 mJumpHeight{};
    /// Downward acceleration from the controller, before applying the jump-specific rate.
    f32 mJumpArcScale{};
    f32 mJumpArcRate = 1.0f;
    /// Vertical takeoff speed used by the animation and the separate collision test arc.
    f32 mJumpSpeed{};
    f32 mCheckJumpSpeed{};
    f32 mCapsuleRadius{};
    f32 mLowerVertexY{};
    f32 mForwardSpeedScale = 1.0f;
    /// Offset used when the nav mesh cannot supply the width of the obstacle.
    f32 mFallbackTakeoffOffset{};
    f32 mCapsuleCenterZ{};
    /// The AS names that play the jump, one per gear.
    const JumpASNames* mJumpASNames{};
    /// The frame of the gear animation at which the jump animation starts.
    f32 mJumpStartFrame{};
    /// Number of frames the jump animation lasts.
    f32 mJumpFrameSpan{};
    /// Number of frames the gear-top ramp takes.
    f32 mGearTopRampFrames{};
    /// Smallest rate of the gear-top ramp.
    f32 mMinGearTopRampRate{};
    /// Duration of the jump animation, in frames at 30 fps.
    f32 mJumpAnimDuration{};
    f32 mLandingProbeTime{};
    /// Allowed deviation from the ideal takeoff point as a fraction of the approach distance.
    f32 mTakeoffToleranceRatio = 0.5f;
    s32 mSegmentsPerHalfArc = 2;
};
KSYS_CHECK_SIZE_NX150(HorseJumpChecker, 0x68);

}  // namespace uking::act
