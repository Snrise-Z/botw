#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <nn/g3d/g3d_ICalculateBlendWeightCallback.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/AS/asAnimationAssetHeader.h"
#include "KingSystem/Resource/Actor/resResourceASSetting.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
struct BoneAccessKey;
class ModelNW;
class PartialSkeletalAnmBase;
}  // namespace gsys

namespace ksys::as {

class AnmBindContext;

// One entry in AnimSequence's sequence pool.
class Sequence {
    friend class ASList;
    friend class AnmBindContext;

public:
    Sequence();
    ~Sequence();

    /// Drops the active animations and their blend sources and resets the playback state.
    void reset();
    /// Resets only an active animation, optionally starting its outgoing transition first.
    bool reset(bool transition);

    /// Whether the animation on this sequence is currently being played.
    bool isPlaying() const;

    /// Whether an animation object is bound to this sequence.
    bool hasAnim() const;

    /// Whether the frame @a frame of the animation of this sequence lies in the range of the
    /// sequence that this one was linked to with linkSequences().
    bool isFrameInRange(f32 frame) const;

    /// Whether the animation on this sequence has finished playing.
    /// The body (0x7101162fe8) has not been decompiled yet; only its signature is known.
    bool isFinished() const;

    /// Whether the element that is currently applied to the sequence, i.e. mAnimObj, reports that
    /// its animation has finished. Unlike isFinished(), this asks the element tree itself.
    /// The body (0x7101162f2c) has not been decompiled yet; only its signature is known.
    bool isElementFinished() const;

    /// Sets the amount of the model effect applied to the sequence's animation.
    void setModelEffectAmount(f32 amount);
    f32 getModelEffectAmount() const;

    /// Sets the frame of the sequence's animation.
    void setFrame(f32 frame);
    /// When enabled, use the configured duration instead of the normal end of the frame range.
    void setFrameRatio(f32 ratio, bool use_duration);

    /// Resets the frame of the sequence's animation to @a frame.
    /// The body (0x7101163298) has not been decompiled yet; only its signature is known.
    void resetFrame(f32 frame);

    /// Sets the playback rate of the sequence's animation.
    /// The body (0x7101163100) has not been decompiled yet; only its signature is known.
    void setRate(f32 rate);

    /// Returns the name of the AS assigned to this sequence, or an empty string if no animation
    /// object is bound.
    const sead::SafeString& getASName() const;

    void accumulateAnimDrivenMotion(sead::Vector3f* move, sead::Vector3f* rot,
                                    const gsys::BoneAccessKey& key);

    /// Submits the current animation and its blend sources to the shared binding context.
    void collectAnmBindTargets(const gsys::PartialSkeletalAnmBase* partial,
                               AnmBindContext* context);
    void setBoneWeightRange(s32 first_slot, s32 split_slot, s32 end_slot, s32 range_index,
                            res::ASSetting::BoneParams* params);
    /// Adjusts the weight for arg.mBoneIndex if the animation slot belongs to this sequence.
    bool applyBoneWeight(nn::g3d::ICalculateBlendWeightCallback::CallbackArg& arg,
                         gsys::ModelNW* model, s32 skeletal_anm_index) const;

private:
    enum Flag : u16 {
        /// A skeletal asset requested a slot, even if no slot was available.
        SkeletalAnmRequested = 1 << 4,
        SkeletalAnmBound = 1 << 5,
    };

    /// The animation asset this sequence plays. Only its header is modelled; the work table that
    /// follows it is not decompiled yet.
    AnimationAssetHeader* mSkeletalAnm = nullptr;  // 0x00
    /// The sequence set this sequence belongs to. Its type (ASList::SequenceSet) cannot be named
    /// here because ASList.h includes this header.
    void* mSequenceSet = nullptr;  // 0x08

    /// Base weight applied to the sequence's animations when they are applied to the model.
    f32 mWeight = 1.0f;  // 0x10

    /// The animation objects the sequence blends between. mAnimObj is the animation currently
    /// being applied; the other two are kept as blend sources.
    void* mAnimObj = nullptr;   // 0x18
    void* mAnimObj2 = nullptr;  // 0x20
    void* mAnimObj3 = nullptr;  // 0x28

    /// Blend weights of mAnimObj and mAnimObj2.
    f32 mBlendWeight = 1.0f;      // 0x30
    f32 mPrevBlendWeight = 1.0f;  // 0x34

    /// Fade counter and rate used while the blend weights are updated.
    f32 mFadeCounter = 0.0f;  // 0x38
    f32 mFadeRate = 0.0f;     // 0x3c

    /// Animation state flags; bit 0 is set once the animation has finished.
    u16 mFlags = 0;  // 0x40
    /// Slot index reported by the editor's AS path log.
    u8 mSlot = 0;  // 0x42
    /// Which of the blend slots mAnimObj/mAnimObj2/mAnimObj3 are bound to.
    u8 mBindFlags = 0;  // 0x43
    /// Set while the sequence keeps looping its animation.
    u8 mIsLoop = 1;  // 0x44
    /// Set when only a single animation may be applied, i.e. blending is disabled.
    u8 mIsSingleAnim = 0;  // 0x45

    /// The sequence this one synchronises its animation state with.
    Sequence* mLinkedSequence = nullptr;  // 0x48

    /// Skeletal animation slots [first, split) and [split, end) use complementary bone weights.
    struct BoneWeightRange {
        s16 mFirstSlot = 0;                                 // 0x00
        s16 mSplitSlot = 0;                                 // 0x02
        s16 mEndSlot = 0;                                   // 0x04
        res::ASSetting::BoneParams* mBoneParams = nullptr;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(BoneWeightRange, 0x10);
    sead::SafeArray<BoneWeightRange, 3> mBoneWeightRanges;  // 0x50

    /// Start and end frame of the animation; the blend weights are derived from them.
    f32 mStartFrame = 0.0f;  // 0x80
    f32 mEndFrame = 1.0f;    // 0x84

    /// The container element and its resource that the current blend was set up from.
    void* mPlayContainer = nullptr;          // 0x88
    void* mPlayContainerResource = nullptr;  // 0x90
};
static_assert(sizeof(Sequence) == 0x98);

}  // namespace ksys::as
