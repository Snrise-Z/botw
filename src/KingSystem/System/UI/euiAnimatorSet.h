#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the (not yet decompiled) eui animation set type used by the UI code.

namespace sead {
class Heap;
}

namespace eui {

class Animator;

/// A group of animators that can be selected and played as one unit.
class AnimatorSet {
    SEAD_RTTI_BASE(AnimatorSet)

public:
    AnimatorSet();
    virtual ~AnimatorSet();

    void allocBuffer(u32 count, sead::Heap* heap);
    void setBuffer(u32 count, Animator** animators);
    void setAnimator(u32 index, Animator* animator);
    void select(u32 index);
    void SetSkipFirstFrameAll(bool skip);
    void SetSoundLinkAll(bool link);

private:
    s32 mCount = 0;                   // 0x08
    Animator** mAnimators = nullptr;  // 0x10
    Animator* mCurrent = nullptr;     // 0x18
};
KSYS_CHECK_SIZE_NX150(AnimatorSet, 0x20);

}  // namespace eui
