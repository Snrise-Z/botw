#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>

#include "Game/Actor/actEnemy.h"

namespace ksys::res {
class GParamListObjectGuardian;
}

namespace uking::act {

class GuardianMoveBase;

/// A Guardian (Decayed, Stalker or Skywatcher). Only the members used by the Guardian actions
/// have been modelled so far.
class Guardian : public Enemy {
    SEAD_RTTI_OVERRIDE(Guardian, Enemy)
public:
    /// The movement state that GuardianMoveDirCalc::calcMoveDir and the Guardian actions fill in,
    /// and that the movement controllers consume in calcMove and applyMove.
    class MoveCtl {
    public:
        sead::Vector3f mDir;         // 0x00
        sead::Vector3f mDir2;        // 0x0c
        f32 mDist;                   // 0x18
        sead::Vector3f mCurrentPos;  // 0x1c
        u8 _28[0xc];                 // 0x28
        sead::Vector3f mRightDir;    // 0x34
        sead::Vector3f mUpDir;       // 0x40
        /// Transform of the Guardian's body.
        sead::Matrix34f mBodyMtx;   // 0x4c
        u8 _7c[0x30];               // 0x7c
        sead::Vector3f mBodyRight;  // 0xac
        /// The right direction of the body that the Guardian actions saved last.
        sead::Vector3f mSavedRightDir;  // 0xb8
        /// Up direction of the Guardian's body.
        sead::Vector3f mBodyUp;  // 0xc4
        /// Position of the Guardian's body.
        sead::Vector3f mBodyPos;  // 0xd0
        /// Direction the body is tilted towards.
        sead::Vector3f mTiltDir;  // 0xdc
        /// Direction of the slope the body is standing on.
        sead::Vector3f mSlopeDir;  // 0xe8
        u8 _f4[0x10];              // 0xf4
        /// Offset of the feet from the body.
        sead::Vector3f mFootOffset;  // 0x104
        /// Direction the feet point towards.
        sead::Vector3f mFootDir;  // 0x110
        u8 _11c[0xc];             // 0x11c
        /// Value that the legs use to advance the step cycle.
        f32 mStepValue;    // 0x128
        f32 mStanceTimer;  // 0x12c
        f32 mDeltaTime;    // 0x130
        /// Whether the body touched the ground in this frame.
        bool mHasContact;  // 0x134
        u8 _135[0xf];      // 0x135
        /// Number of legs the Guardian has.
        s32 mNumLegs;         // 0x144
        u8 _148[4];           // 0x148
        f32 mFrameRate;       // 0x14c
        Guardian* mGuardian;  // 0x150
        /// Legs that touch the ground in this frame.
        u32 mGroundedLegMask;  // 0x158
        /// Legs that touch the ground in this frame but did not in the previous frame.
        u32 mGroundContactMask;  // 0x15c
        /// Legs that left the ground in this frame.
        u32 mAirborneLegMask;  // 0x160
        /// World position of the root of every leg, as the Guardian actions filled it in.
        sead::Vector3f mLegPos[6];  // 0x164
        /// Transformed position of every leg root, as computed by applyMove.
        sead::Vector3f mLegPos2[6];  // 0x1ac
        u8 _1f4[0x28];               // 0x1f4
        u8 _21c[0xc];                // 0x21c
        /// Debug flags of the Guardian; bit 0 enables the debug output of applyMove.
        u32 mDebugFlags;  // 0x228
    };
    KSYS_CHECK_SIZE_NX150(MoveCtl, 0x230);

    /// Switches the Guardian to the given mode. Resets the mode timer.
    void setMode(s32 mode);

public:
    /// Flags that the Guardian sets to freeze parts of the movement controller.
    /// Bit 1 of mControllerFlags stops the legs whose feet are off the ground from receiving
    /// their point impulse, and bit 0 of mImpulseFlags disables all impulses of the movement
    /// controller.
    /* 0x14c8 */ sead::BitFlag8 mControllerFlags;
    /* 0x14c9 */ u8 _14c9;
    /* 0x14ca */ sead::BitFlag8 mImpulseFlags;
    /* 0x14cb */ u8 _14cb;
    /* 0x14cc */ u16 _14cc;
    /// Index of the leg that receives a point impulse, or -1 if no leg is pushed.
    /* 0x14ce */ s8 mImpulseLegIndex = -1;
    /* 0x14cf */ u8 _14cf;
    /* 0x14d0 */ u64 _14d0;

public:
    /// The mode the Guardian is currently in. Set by Guardian::setMode and read by the Guardian
    /// actions. mModeTimer is reset whenever the mode changes.
    /* 0x14d8 */ s32 mMode;
    /* 0x14dc */ f32 mModeTimer;

private:
    /* 0x14e0 */ u64 _14e0;
    /* 0x14e8 */ u64 _14e8;
    /* 0x14f0 */ f32 _14f0;
    /* 0x14f4 */ u32 _14f4;
    /* 0x14f8 */ u8 _14f8[0x15b0 - 0x14f8];

public:
    /// The movement controller that the Guardian actions use to move the Guardian.
    /* 0x15b0 */ GuardianMoveBase* mMoveController = nullptr;

    /// Returns the offset of the leg at @a index in the body's local XZ plane.
    const sead::Vector2f& getLegOffset(s32 index) const {
        return mLegOffsets[index < mLegOffsetCount ? index : 0];
    }

    /// Returns whether the leg at @a index can be moved in this frame.
    bool isLegAttached(s32 index) const;

    /// Count of the leg offsets below.
    /* 0x15b8 */ s32 mLegOffsetCount = 0;
    /* 0x15bc */ u32 _15bc = 0;
    /// Offsets of the legs in the body's local XZ plane.
    /* 0x15c0 */ sead::Vector2f* mLegOffsets = nullptr;

private:
    /* 0x15c8 */ u8 _15c8[0x18fc - 0x15c8];

public:
    /// Squared distance between the chase target's position and the Guardian's home position.
    /// Filled in by Guardian::updateHomeAndTargetDistSq.
    /* 0x18fc */ f32 mTargetToHomeDistSq;

private:
    /* 0x1900 */ u8 _1900[0x1950 - 0x1900];
};
KSYS_CHECK_SIZE_NX150(Guardian, 0x1950);

/// Returns the Guardian section of the actor's general parameter list.
ksys::res::GParamListObjectGuardian* getGParamListObjectGuardian(Guardian* guardian);

}  // namespace uking::act
