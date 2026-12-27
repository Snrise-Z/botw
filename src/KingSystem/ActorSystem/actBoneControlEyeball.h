#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Resource/Actor/resResourceBoneControl.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

class BoneControlEyeball {
public:
    explicit BoneControlEyeball(Actor* actor);
    bool init(const res::BoneControl::EyeBall& settings, sead::Heap* heap);

    bool isEnabled() const { return (mFlags & 1) != 0; }
    void setRotRate(f32 rate) { mRotRate = rate; }

    /// Clears the eyeball's per-bone rotation state.
    /// The body (0x7100d839a8) has not been decompiled yet; only its signature is known.
    void reset();

private:
    /* 0x00 */ Actor* mActor;
    /* 0x08 */ sead::Vector3f mVec = sead::Vector3f::zero;
    /* 0x14 */ f32 mEyeRotRateLR = 0;
    /* 0x18 */ f32 mEyeRotRateUD = 0;
    /* 0x1c */ f32 mMinRotPerFrame = 0;
    /* 0x20 */ f32 mMaxRotPerFrame = 0;
    /* 0x24 */ u32 mFlags = 0;
    /* 0x28 */ f32 mRotRate = 1.0f;
    /* 0x2c */ f32 _2c;  ///< Not accessed by any code.
    /* 0x30 */ s32 mBoneBufferSize = 0;
    /* 0x38 */ void* mBoneBuffer = nullptr;
    /* 0x40 */ s32 mNumBones = 0;
};
KSYS_CHECK_SIZE_NX150(BoneControlEyeball, 0x48);

}  // namespace ksys::act
