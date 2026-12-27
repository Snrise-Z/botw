#include "Game/UI/uiScreenSystemWindowNoBtn.h"
#include "KingSystem/System/UI/euiAnimator.h"

namespace uking::ui {

void ScreenSystemWindowNoBtn::playFadeOutAnim() {
    if (!mFadeOutAnimator || mFadeOutAnimator->mRate != 0.0f)
        return;

    mFadeOutAnimator->PlayAuto(1.0f);
}

void ScreenSystemWindowNoBtn::onUpdate() {
    if ((mAnimFlags & AnimFlag_OpenEnded) || isOpened() ||
        (mFadeOutAnimator && mFadeOutAnimator->mFrame == mFadeOutAnimator->GetFrameSize()))
        mFlags |= 0x20;
}

}  // namespace uking::ui
