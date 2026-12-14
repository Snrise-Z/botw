#include "KingSystem/System/UI/euiCheckKeepButton.h"

#include "KingSystem/System/UI/euiLayoutEx.h"

namespace eui {

CheckKeepButton::CheckKeepButton(const CheckKeepButton& other, LayoutEx* layout, sead::Heap* heap)
    : CheckButton(other, layout, heap) {}

CheckKeepButton::~CheckKeepButton() = default;

const char* CheckKeepButton::getClassName() const {
    return "CheckKeepButton";
}

void CheckKeepButton::Uncheck() {
    if (!mCheckEnabled)
        return;
    if (!mChecked)
        return;
    if (IsPlayDisableAnim())
        return;

    if (mAnimatorCheck)
        mAnimatorCheck->Play(Animator::Once, -1.0f);

    mChecked = false;
}

void CheckKeepButton::StartDown() {
    AnimButton::StartDown();

    if (!mCheckEnabled)
        return;
    if (mChecked)
        return;
    if (IsPlayDisableAnim())
        return;

    if (mAnimatorCheck)
        mAnimatorCheck->Play(Animator::Once, 1.0f);

    mChecked = true;
}

}  // namespace eui
