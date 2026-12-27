#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Resource/Actor/resResourceBoneControl.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

class BoneControlSpine {
public:
    explicit BoneControlSpine(Actor* actor);
    bool init(const res::BoneControl::Spine& settings, sead::Heap* heap);

    bool isEnabled() const { return (mStateFlags & 1) != 0; }
    void setRateScale(f32 rate) { mRateScale = rate; }

    void setLookAtPos(const sead::Vector3f& pos) { mLookAtPos = pos; }

    void setBattleMode(bool enabled) {
        if (enabled)
            mFlags |= 0x10;
        else
            mFlags &= ~0x10;
    }

    void beginShortRangeAlignment() {
        mStateFlags |= 0x2;
        setBattleMode(true);
    }

    void setShortRangeAlignmentMode(s32 mode) {
        switch (mode) {
        case 1:
            mStateFlags |= 0x80;
            break;
        case 2:
            mStateFlags = (mStateFlags & ~0xc40) | 0x40;
            break;
        }
    }

    void endShortRangeAlignment() {
        setBattleMode(false);
        mStateFlags &= ~0xc0;
    }

    /// Clears the spine's per-bone rotation state.
    /// The body (0x7100d86bd8) has not been decompiled yet; only its signature is known.
    void reset();

    /// Sets the up/down rotation rate used for the spine's neck chain. Values that are not in
    /// (0, 1] are ignored.
    /// The body (0x7100d8a9d0) has not been decompiled yet; only its signature is known.
    void setSpineRotRateUD(const f32* rate);
    /// Sets the up/down rotation rate used to return the spine's neck chain. Values that are not
    /// in (0, 1] are ignored.
    /// The body (0x7100d8a9ec) has not been decompiled yet; only its signature is known.
    void setSpineRetRotRateUD(const f32* rate);

    void resetSpineRotRateUD() { mSpineRotRateUD = mSpineRotRateLR; }
    void resetSpineRetRotRateUD() { mSpineRetRotRateUD = mSpineRetRotRateLR; }

    /// Sets the horizontal offset and optionally compensates the existing rotation (0x7100d8a830).
    void setNeckAngleOffsetLR(const f32* angle, bool compensate);

private:
    /// One entry of mBoneHandles. The array is allocated with a 0x180-byte stride; every entry
    /// holds a bone handle, an additional access key for the node's base bone and the per-node
    /// rotation state.
    ///
    /// The rotation axes, limits and correction angles are stored twice: the values that come
    /// from the resource and the "current" values that the calculation uses. The current values
    /// are derived from the resource values and are rescaled when a behavior overrides the spine
    /// parameters; the axes can also be overridden directly.
    class SpineBone : public BoneHandle {
    public:
        /* 0xa8 */ gsys::BoneAccessKeyEx mBaseKey;
        /// Whether the node is rotated around the world axes instead of its own.
        /* 0xe0 */ bool mIsRotWorldAxis;
        /// Rotation axis of the LR and UD angles (indices into the axis table).
        /* 0xe4 */ s32 mAxisLR;
        /* 0xe8 */ s32 mAxisUD;
        /* 0xec */ s32 mCurAxisLR;
        /* 0xf0 */ s32 mCurAxisUD;
        /// Rotation limits, in radians.
        /* 0xf4 */ f32 mLimitL;
        /* 0xf8 */ f32 mLimitR;
        /* 0xfc */ f32 mLimitU;
        /* 0x100 */ f32 mLimitD;
        /* 0x104 */ f32 mCurLimitL;
        /* 0x108 */ f32 mCurLimitR;
        /* 0x10c */ f32 mCurLimitU;
        /* 0x110 */ f32 mCurLimitD;
        /// Rotation limits that are used while the actor is fighting.
        /* 0x114 */ f32 mLimitBattleL;
        /* 0x118 */ f32 mLimitBattleR;
        /* 0x11c */ f32 mLimitBattleU;
        /* 0x120 */ f32 mLimitBattleD;
        /* 0x124 */ f32 mCurLimitBattleL;
        /* 0x128 */ f32 mCurLimitBattleR;
        /* 0x12c */ f32 mCurLimitBattleU;
        /* 0x130 */ f32 mCurLimitBattleD;
        /// Rotation of the node that is applied in the current frame.
        /* 0x134 */ f32 mAngleLR;
        /* 0x138 */ f32 mAngleUD;
        /* 0x13c */ f32 mMinRotPerFrame;
        /* 0x140 */ f32 mMaxRotPerFrame;
        /* 0x144 */ f32 mCurMinRotPerFrame;
        /* 0x148 */ f32 mCurMaxRotPerFrame;
        /// Whether a correction rotation is added to the node's rotation.
        /* 0x14c */ bool mIsEnableCorrect;
        /* 0x150 */ s32 mAxisCorrect;
        /* 0x154 */ s32 mCurAxisCorrect;
        /// Correction angle, weighted by how much of the node's rotation limit is used.
        /* 0x158 */ f32 mLCorrect;
        /* 0x15c */ f32 mRCorrect;
        /* 0x160 */ f32 mCurLCorrect;
        /* 0x164 */ f32 mCurRCorrect;
        /* 0x168 */ f32 mBattleLCorrect;
        /* 0x16c */ f32 mBattleRCorrect;
        /* 0x170 */ f32 mCurBattleLCorrect;
        /* 0x174 */ f32 mCurBattleRCorrect;
        /// Correction angle that is applied in the current frame.
        /* 0x178 */ f32 mCorrectAngle;
    };
    KSYS_CHECK_SIZE_NX150(SpineBone, 0x180);

    /* 0x00 */ Actor* mActor;
    /* 0x08 */ sead::Vector3f mLookAtPos = sead::Vector3f::zero;
    /* 0x14 */ u32 _14;  ///< Not accessed by any code.
    /* 0x18 */ s32 mNumBoneHandles = 0;
    /* 0x20 */ SpineBone* mBoneHandles = nullptr;
    /// Number of neck nodes; the first mNeckNodeNum bone handles are the neck chain.
    /* 0x28 */ u32 mNeckNodeNum = 0;
    /* 0x30 */ gsys::BoneAccessKeyEx mKey;
    /// Base position offset of the neck chain.
    /* 0x68 */ sead::Vector3f mNeckPosOffset = sead::Vector3f::zero;
    /// Offset added to the look-at/bone position before it is used.
    /* 0x74 */ sead::Vector3f mNeckTargetOffset = sead::Vector3f::zero;
    /// Axis (and angle) of an additional rotation applied to the spine.
    /* 0x80 */ sead::Vector3f mResidualRotAxis = sead::Vector3f::zero;
    /* 0x8c */ u16 mFlags = 0;
    /* 0x90 */ f32 mNeckAngleOffsetLR = 0;
    /* 0x94 */ f32 mNeckAngleOffsetUD = 0;
    /* 0x98 */ f32 mSpineRotRateLR = 0;
    /* 0x9c */ f32 mSpineRotRateUD = 0;
    /* 0xa0 */ f32 mSpineRetRotRateLR = 0;
    /* 0xa4 */ f32 mSpineRetRotRateUD = 0;
    /// Accumulated per-node rotation limits.
    /* 0xa8 */ f32 mLimitL = 0;
    /* 0xac */ f32 mLimitR = 0;
    /* 0xb0 */ f32 mLimitU = 0;
    /* 0xb4 */ f32 mLimitD = 0;
    /* 0xb8 */ f32 mBattleLimitL = 0;
    /* 0xbc */ f32 mBattleLimitR = 0;
    /* 0xc0 */ f32 mBattleLimitU = 0;
    /* 0xc4 */ f32 mBattleLimitD = 0;
    /* 0xc8 */ f32 mMinRotPerFrame = 0;
    /* 0xcc */ f32 mMaxRotPerFrame = 0;
    /* 0xd0 */ f32 mRateScale = 1.0f;
    /* 0xd4 */ u32 mStateFlags = 0;
};
KSYS_CHECK_SIZE_NX150(BoneControlSpine, 0xd8);

/// Returns the actor's spine controller, or nullptr if unavailable (0x71011d8a10).
BoneControlSpine* getBoneControlSpine(Actor* actor);

}  // namespace ksys::act
