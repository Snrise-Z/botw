#include "KingSystem/System/UI/euiLayoutEx.h"

#include <devenv/seadEnvUtil.h>

#include "KingSystem/System/UI/euiScreen.h"

namespace eui {

Animator* LayoutEx::createAnimatorAuto(const char* name, bool make_active) {
    return tryCreateAnimatorAuto(name, make_active);
}

Animator* LayoutEx::tryCreateAnimatorAutoWithWarning(const char* name, bool make_active) {
    return tryCreateAnimatorAuto(name, make_active);
}

LayoutEx::LayoutEx(Screen* screen)
    : nn::ui2d::Layout(), mAnimatorIn(nullptr), mAnimatorOut(nullptr), mAnimatorLoop(nullptr),
      mAnimatorTvDrc(nullptr), mScreen(screen), mParentLayout(nullptr), mFlags(0), mAnimState(2) {}

LayoutEx::~LayoutEx() {}

// NON_MATCHING: purely codegen differences; the logic is identical. The compiler spills the region
// value to the stack in a different branch and allocates a few registers differently.
void LayoutEx::doInitializeDefalutAnimator_() {
    if (GetAnimResourceData("In") != nullptr) {
        Animator* animator = tryCreateAnimatorAuto("In", mScreen != nullptr);
        mAnimatorIn = animator;
        if (animator != nullptr) {
            animator->mFlags &= ~Animator::Flag_SoundLink;
            mAnimState = 0;
        }
    }

    if (GetAnimResourceData("Out") != nullptr) {
        Animator* animator = tryCreateAnimatorAuto("Out", false);
        mAnimatorOut = animator;
        if (animator != nullptr)
            animator->mFlags &= ~Animator::Flag_SoundLink;
    }

    Animator* loop = nullptr;
    if (GetAnimResourceData("LoopRandom") != nullptr) {
        loop = tryCreateAnimatorAuto("LoopRandom", false);
        mAnimatorLoop = loop;
        mFlags |= Flag_LoopRandom;
    } else if (GetAnimResourceData("Loop") != nullptr) {
        loop = tryCreateAnimatorAuto("Loop", false);
        mAnimatorLoop = loop;
    } else {
        loop = mAnimatorLoop;
    }
    if (loop != nullptr)
        loop->mFlags &= ~Animator::Flag_SoundLink;

    if (GetAnimResourceData("TvDrc") != nullptr) {
        Animator* animator = tryCreateAnimatorAuto("TvDrc", false);
        mAnimatorTvDrc = animator;
        if (animator != nullptr) {
            animator->mFlags &= ~Animator::Flag_SoundLink;
            animator->Stop(mScreen != nullptr ? static_cast<f32>(mScreen->getDrawTarget()) : 0.0f);
        }
    }

    if (GetAnimResourceData("RegionType") != nullptr) {
        Animator* animator = tryCreateAnimatorAuto("RegionType", false);
        if (animator != nullptr) {
            animator->mFlags &= ~Animator::Flag_SoundLink;
            if (mScreen != nullptr) {
                animator->Stop(static_cast<f32>(sead::EnvUtil::getRegion()));
                animator->Animate();
            }
        }
    } else if (GetAnimResourceData("RegionLanguageType") != nullptr) {
        Animator* animator = tryCreateAnimatorAuto("RegionLanguageType", false);
        if (animator != nullptr) {
            animator->mFlags &= ~Animator::Flag_SoundLink;
            if (mScreen != nullptr) {
                animator->Stop(static_cast<f32>(sead::EnvUtil::getRegionLanguage()));
                animator->Animate();
            }
        }
    }
}

}  // namespace eui
