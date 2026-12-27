#include "Game/UI/uiScreenAppSystemWindowNoBtn.h"
#include "KingSystem/System/UI/euiAnimator.h"

namespace uking::ui {

void ScreenAppSystemWindowNoBtn::playAnimIfStopped() {
    if (!mFadeOutAnimator || mFadeOutAnimator->mRate != 0.0f)
        return;

    mFadeOutAnimator->PlayAuto(1.0f);
}

void ScreenAppSystemWindowNoBtn::openForSensorSearch() {
    mMode = Mode::SensorSearch;
    open(static_cast<OpenOption>(2));
}

void ScreenAppSystemWindowNoBtn::openForAlbum() {
    mMode = Mode::Album;
    open(static_cast<OpenOption>(2));
}

void ScreenAppSystemWindowNoBtn::onUpdate() {
    if ((mAnimFlags & AnimFlag_OpenEnded) || isOpened() ||
        (mFadeOutAnimator && mFadeOutAnimator->mFrame == mFadeOutAnimator->GetFrameSize()))
        mFlags |= 0x20;
}

}  // namespace uking::ui
