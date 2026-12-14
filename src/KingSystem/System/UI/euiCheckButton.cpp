#include "KingSystem/System/UI/euiCheckButton.h"

#include "KingSystem/System/UI/euiLayoutEx.h"

namespace eui {

const char* CheckButton::getClassName() const {
    return "CheckButton";
}

CheckButton::CheckButton(const CheckButton& other, LayoutEx* layout, sead::Heap* heap)
    : AnimButton() {
    mChecked = other.mChecked;
    mAnimatorCheck = nullptr;

    AnimButton::CloneImpl_(other, layout, heap);

    mAnimatorCheck = layout->tryCreateAnimatorAutoWithWarning(other.mAnimatorCheck->mTagName, true);
    mAnimatorCheck->mFlags |= Animator::Flag_SkipFirstFrame;
    mAnimatorCheck->mFlags &= ~Animator::Flag_SoundLink;
}

void CheckButton::Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    AnimButton::Build(src, layout);

    mAnimatorCheck =
        layout->tryCreateAnimatorAutoWithWarning(src.FindFunctionalAnimName("Check"), true);
    mAnimatorCheck->mFlags |= Animator::Flag_SkipFirstFrame;
    mAnimatorCheck->mFlags &= ~Animator::Flag_SoundLink;
}

void CheckButton::StartDown() {
    AnimButton::StartDown();

    if (!mCheckEnabled)
        return;
    if (IsPlayDisableAnim())
        return;

    if (mAnimatorCheck)
        mAnimatorCheck->Play(Animator::Once, mChecked ? -1.0f : 1.0f);

    mChecked = !mChecked;
}

bool CheckButton::UpdateDown() {
    const bool done = AnimButton::UpdateDown();

    if (!mCheckEnabled)
        return done;
    if (!mAnimatorCheck)
        return done;
    if (IsPlayDisableAnim())
        return done;

    if (mChecked)
        return done && mAnimatorCheck->mFrame == static_cast<f32>(mAnimatorCheck->GetFrameSize());

    return done && mAnimatorCheck->mFrame == 0.0f;
}

}  // namespace eui
