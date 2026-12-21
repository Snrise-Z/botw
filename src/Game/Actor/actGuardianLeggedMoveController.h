#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadTypedBitFlag.h>

#include "Game/Actor/actGuardian.h"
#include "Game/Actor/actGuardianMoveBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class CapsuleRigidBody;
class RigidBody;
}  // namespace ksys::phys

namespace uking::act {

/// Movement controller of the legged Guardians.
///
/// applyMove turns the direction the Guardian actions asked for into impulses for the body of the
/// Guardian and moves the capsule rigid body of every leg towards the ground.
class GuardianLeggedMoveController : public GuardianMoveBase {
    SEAD_RTTI_OVERRIDE(GuardianLeggedMoveController, GuardianMoveBase)
public:
    /// Bits of the controller's flag word. applyMove hands them to updateLegs in MoveParam::mFlags.
    enum class Flag : u32 {
        /// Set by the virtual function that requests a reset of the controller's flags; cleared by
        /// applyMove once the flags have been copied into the parameters of the legs.
        ResetRequested = 1 << 0,
        /// Set by updateStance when the body stayed tilted for longer than the stance limit;
        /// cleared again once the stance timer has run out.
        LongStance = 1 << 1,
        /// Set by updateStance while the body is tilted, i.e. while its up direction is below
        /// the tilt threshold.
        IsTilted = 1 << 2,
    };

    GuardianLeggedMoveController();
    ~GuardianLeggedMoveController() override;

    /// A scalar value that is low-pass filtered with a pair of tuning coefficients. The value the
    /// controller consumes is mOut.
    struct ValueSmoother {
        f32 mValue;       // 0x00
        f32 mTarget;      // 0x04
        f32 mDelta;       // 0x08
        f32 mCoefA;       // 0x0c
        f32 mDerivative;  // 0x10
        f32 mCoefB;       // 0x14
        f32 mAverage;     // 0x18
        f32 mCoefC;       // 0x1c
        f32 mOut;         // 0x20
    };
    KSYS_CHECK_SIZE_NX150(ValueSmoother, 0x24);

    /// The three-component version of ValueSmoother that the controller uses for the offset of
    /// the body and for its velocity.
    struct Vec3Smoother {
        sead::Vector3f mOffset;      // 0x00
        sead::Vector3f mValue;       // 0x0c
        sead::Vector3f mPrev;        // 0x18
        f32 mCoefA;                  // 0x24
        sead::Vector3f mDerivative;  // 0x28
        f32 mCoefB;                  // 0x34
        sead::Vector3f mAverage;     // 0x38
        f32 mCoefC;                  // 0x44
        sead::Vector3f mOut;         // 0x48
    };
    KSYS_CHECK_SIZE_NX150(Vec3Smoother, 0x54);

    /// A heap-allocated array of per-leg values. Indexing past the end of the array falls back to
    /// the first element.
    template <typename T>
    struct LegArray {
        T* operator[](s32 i) const { return mData + (i < mCount ? i : 0); }

        s32 mCount = 0;      // 0x00
        u8 _4[4];            // 0x04
        T* mData = nullptr;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(LegArray<ValueSmoother>, 0x10);

    /// The state of one leg. The controller keeps a capsule rigid body per leg and moves it
    /// towards the position the leg should touch the ground at.
    struct Leg {
        u8 _0[0x80];                          // 0x00
        ksys::phys::CapsuleRigidBody* mBody;  // 0x80
        u32 mFlags;                           // 0x88
        u8 _8c[0x10];                         // 0x8c
        f32 mBlend;                           // 0x9c
    };
    KSYS_CHECK_SIZE_NX150(Leg, 0xa0);

    /// The movement parameters that applyMove interpolates from the tuning table with the speed
    /// factor and hands to updateLegs.
    struct MoveParam {
        f32 mSpeedFactor;        // 0x00
        f32 mStepCycleDuration;  // 0x04
        f32 mStepPhaseRate;      // 0x08
        f32 mStepWidth;          // 0x0c
        f32 mStepHeight;         // 0x10
        f32 mStepLength;         // 0x14
        f32 mLegSpread;          // 0x18
        f32 mLegScale;           // 0x1c
        f32 mLegRadius;          // 0x20
        f32 mFootReach;          // 0x24
        f32 mFootHeight;         // 0x28
        u32 mFlags;              // 0x2c
    };
    KSYS_CHECK_SIZE_NX150(MoveParam, 0x30);

    s32 collectPositions(TargetPosCandidateList* list) override;
    s32 getComponentCount() const;

    /// Applies the movement that the Guardian actions asked for in @a move.
    void applyMove(Guardian::MoveCtl* move) override;

private:
    /// Advances the stance timer and the stance factor that applyMove depends on.
    void updateStance(Guardian::MoveCtl* move);

    /// Updates the capsule rigid bodies of the legs.
    void updateLegs(Guardian::MoveCtl* move, const MoveParam* param, s32 dir_index);

    /* 0x68 */ u8 _68[4];                                       // 0x68
    /* 0x6c */ Vec3Smoother mBodyOffset;                        // 0x6c
    /* 0xc0 */ Vec3Smoother mBodyVelocity;                      // 0xc0
    /* 0x118 */ LegArray<ValueSmoother> mLegHeightSmoothers;    // 0x118
    /* 0x128 */ LegArray<ValueSmoother> mLegVelocitySmoothers;  // 0x128
    /* 0x138 */ LegArray<f32> mLegLiftSmoothers;                // 0x138
    /* 0x148 */ LegArray<Leg> mLegs;                            // 0x148
    /// Time the step cycle has been running, in frames. Advanced by updateLegs.
    /* 0x158 */ f32 mStepTimer;                   // 0x158
    /* 0x15c */ u8 _15c[0xc];                     // 0x15c
    /* 0x168 */ f32 mSpeedFactor;                 // 0x168
    /* 0x16c */ sead::Vector3f mMoveDir;          // 0x16c
    /* 0x178 */ sead::TypedBitFlag<Flag> mFlags;  // 0x178
    /* 0x17c */ f32 mStanceFactor;                // 0x17c
    /* 0x180 */ u8 _180[0x270 - 0x180];           // 0x180
                                                  /// Time the body has spent tilted, in frames.
    /* 0x270 */ f32 mStanceTimer;                 // 0x270
};
KSYS_CHECK_SIZE_NX150(GuardianLeggedMoveController, 0x278);

/// Writes the XZ direction at @a index of @a count evenly spaced directions around a circle.
void calcXZDirFromCircleDivision(sead::Vector3f* dir, s32 index, s32 count);

/// Rotates the XZ part of @a dir towards the Z axis by @a angle radians.
void rotateVec3XZByAngleXTowardZ(sead::Vector3f* dir, f32 angle);

constexpr GuardianLeggedMoveController::Flag operator|(GuardianLeggedMoveController::Flag a,
                                                       GuardianLeggedMoveController::Flag b) {
    return GuardianLeggedMoveController::Flag(u32(a) | u32(b));
}

}  // namespace uking::act
