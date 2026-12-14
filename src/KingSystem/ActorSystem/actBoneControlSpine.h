#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

class BoneControlSpine {
public:
    explicit BoneControlSpine(Actor* actor);

private:
    /// One entry of mBoneHandles. The array is allocated with a 0x180-byte stride; every entry
    /// holds a bone handle, an additional access key for the node's base bone and the per-node
    /// rotation state (only the handle and the access key are modelled so far).
    class SpineBone : public BoneHandle {
    public:
        /* 0xa8 */ gsys::BoneAccessKeyEx mBaseKey;
        /* 0xe0 */ u8 _e0[0x180 - 0xe0];
    };
    KSYS_CHECK_SIZE_NX150(SpineBone, 0x180);

    /* 0x00 */ Actor* mActor;
    /* 0x08 */ sead::Vector3f mLookAtPos = sead::Vector3f::zero;
    /* 0x14 */ u32 _14;  // padding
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
    /* 0xb0 */ f32 mLimitD = 0;
    /* 0xb4 */ f32 mLimitU = 0;
    /* 0xb8 */ f32 mBattleLimitL = 0;
    /* 0xbc */ f32 mBattleLimitR = 0;
    /* 0xc0 */ f32 mBattleLimitD = 0;
    /* 0xc4 */ f32 mBattleLimitU = 0;
    /* 0xc8 */ f32 mMinRotPerFrame = 0;
    /* 0xcc */ f32 mMaxRotPerFrame = 0;
    /* 0xd0 */ f32 mRateScale = 1.0f;
    /* 0xd4 */ u32 mStateFlags = 0;
};
KSYS_CHECK_SIZE_NX150(BoneControlSpine, 0xd8);

}  // namespace ksys::act
