#include "Game/UI/uiGuideStatePart.h"

#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

GuideStatePart::GuideStatePart() = default;

void GuideStatePart::init(eui::LayoutEx* layout) {
    if (!layout)
        return;

    mLayout = layout;
    mAnimator = mLayout->tryCreateAnimatorAuto("GuideState", false);
    if (mAnimator) {
        mHasDirection = true;
        mAnimator->Stop(0.0f);
    }
}

void GuideStatePart::setPrevNextState(bool prev, bool next) {
    if (!mAnimator)
        return;

    mHasDirection = prev || next;
    f32 frame;
    if (!mHasDirection)
        frame = 3.0f;
    else if (!next)
        frame = 2.0f;
    else if (!prev)
        frame = 1.0f;
    else
        frame = 0.0f;
    mAnimator->Stop(frame);
}

void GuideStatePart::setArrowLayouts(eui::LayoutEx* left, eui::LayoutEx* right) {
    mLeftArrow = left;
    mRightArrow = right;
}

void GuideStatePart::updateFromLayouts(bool prev, bool next) {
    if (mLeftArrow)
        prev = mLeftArrow->mAnimState == 1 || mLeftArrow->mAnimState == 2;
    if (mRightArrow)
        next = mRightArrow->mAnimState == 1 || mRightArrow->mAnimState == 2;

    setPrevNextState(prev, next);
    if (!mHasDirection)
        return;

    if (prev && mLeftArrow && mLayout && mLeftArrow->mAnimatorLoop && mLayout->mAnimatorLoop)
        mLayout->mAnimatorLoop->Synchronize(*mLeftArrow->mAnimatorLoop);
    else if (mRightArrow && mLayout && mRightArrow->mAnimatorLoop && mLayout->mAnimatorLoop)
        mLayout->mAnimatorLoop->Synchronize(*mRightArrow->mAnimatorLoop);
}

}  // namespace uking::ui
