#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {

class Animator;
class LayoutEx;

/// A group of animators that can be selected and played as one unit.
class AnimatorSet {
    SEAD_RTTI_BASE(AnimatorSet)

public:
    AnimatorSet();
    AnimatorSet(const AnimatorSet& other, LayoutEx* layout, sead::Heap* heap);
    virtual ~AnimatorSet();

    void allocBuffer(s32 count, sead::Heap* heap);
    void setBuffer(s32 count, Animator** animators);
    void setAnimator(u32 index, Animator* animator);
    Animator* select(u32 index);
    void SetSkipFirstFrameAll(bool skip);
    void SetSoundLinkAll(bool link);

    /// Returns the animator at the given index, or the first animator if the index is out of
    /// range.
    Animator*& getAnimator(s32 index) {
        if (u32(index) < u32(mCount))
            return mAnimators[index];
        return mAnimators[0];
    }

    Animator* getAnimator(s32 index) const {
        if (u32(index) < u32(mCount))
            return mAnimators[index];
        return mAnimators[0];
    }

    Animator* getCurrent() const { return mCurrent; }

private:
    s32 mCount = 0;                   // 0x08
    Animator** mAnimators = nullptr;  // 0x10
    Animator* mCurrent = nullptr;     // 0x18
};
KSYS_CHECK_SIZE_NX150(AnimatorSet, 0x20);

}  // namespace eui
