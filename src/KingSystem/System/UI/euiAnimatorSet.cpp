#include "KingSystem/System/UI/euiAnimatorSet.h"

#include <basis/seadNew.h>

#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace eui {

AnimatorSet::AnimatorSet() = default;

AnimatorSet::AnimatorSet(const AnimatorSet& other, LayoutEx* layout, sead::Heap* heap) {
    if (other.mCount == 0)
        return;

    allocBuffer(other.mCount, heap);

    Animator** animators = other.mAnimators;
    const u32 count = u32(other.mCount);
    for (s32 i = 0; i < count; i++) {
        Animator* animator = animators[i];
        if (animator == nullptr)
            continue;

        const bool make_active = animator == other.mCurrent;
        Animator* new_animator = layout->createAnimatorAuto(animator->mTagName, make_active);
        getAnimator(i) = new_animator;
        if (make_active)
            mCurrent = getAnimator(i);
    }
}

AnimatorSet::~AnimatorSet() = default;

void AnimatorSet::allocBuffer(s32 count, sead::Heap* heap) {
    if (count >= 1) {
        Animator** animators = new (heap, 8, std::nothrow) Animator*[count];
        if (animators != nullptr) {
            mCount = count;
            mAnimators = animators;
        }
    }

    const s32 num = mCount;
    for (s32 i = 0; i < num; i++)
        mAnimators[i] = nullptr;
}

void AnimatorSet::setBuffer(s32 count, Animator** animators) {
    if (count >= 1 && animators != nullptr) {
        mCount = count;
        mAnimators = animators;
    }

    const s32 num = mCount;
    for (s32 i = 0; i < num; i++)
        mAnimators[i] = nullptr;
}

void AnimatorSet::setAnimator(u32 index, Animator* animator) {
    getAnimator(index) = animator;
    if (mCurrent == nullptr)
        mCurrent = animator;
}

Animator* AnimatorSet::select(u32 index) {
    Animator* animator = getAnimator(index);
    Animator* current = mCurrent;
    if (current != animator) {
        current->nn::ui2d::AnimTransform::SetEnabled(false);
        current->mRate = 0.0f;
        mCurrent = animator;
    }

    return animator;
}

void AnimatorSet::SetSkipFirstFrameAll(bool skip) {
    Animator** animators = mAnimators;
    const u32 count = u32(mCount);
    for (u32 i = 0; i < count; i++) {
        Animator* animator = animators[i];
        if (animator == nullptr)
            continue;

        if (skip)
            animator->mFlags |= Animator::Flag_SkipFirstFrame;
        else
            animator->mFlags &= ~Animator::Flag_SkipFirstFrame;
    }
}

void AnimatorSet::SetSoundLinkAll(bool link) {
    Animator** animators = mAnimators;
    const u32 count = u32(mCount);
    for (u32 i = 0; i < count; i++) {
        Animator* animator = animators[i];
        if (animator == nullptr)
            continue;

        if (link)
            animator->mFlags |= Animator::Flag_SoundLink;
        else
            animator->mFlags &= ~Animator::Flag_SoundLink;
    }
}

}  // namespace eui
