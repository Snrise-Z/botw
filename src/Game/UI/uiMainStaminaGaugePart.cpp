#include "Game/UI/uiMainStaminaGaugePart.h"

#include <math/seadMathCalcCommon.h>
#include "Game/UI/uiManager.h"
#include "Game/UI/uiUtils.h"

namespace uking::ui {

// NON_MATCHING: the compiler moves the timer restart path to the end and puts the
// PlayAuto tail call before the shared return instead of after it.
void MainStaminaGaugePart::onUpdateHook() {
    if (!mFullAnim)
        return;

    const bool full = mMaxValue == mValue;
    const bool just_filled = full && mPrevValue != mMaxValue;
    if (!full)
        initDurationTimerSeconds(&mFullTimer, 1.0f);
    updateDurationTimer(&mFullTimer);

    if (just_filled && !isMainScreenGaugeHidden() && mLayout && mLayout->mAnimState == 2 &&
        mFullAnim->mRate == 0.0f) {
        mFullAnim->PlayAuto(1.0f);
    }
}

void MainStaminaGaugePart::onOpenHook() {
    if (mMaxValue == mValue) {
        resetDurationTimerToEnd(&mFullTimer);
        if (mState == &StaminaGaugePart::stateTrackValue && !isEventPlaying() && !mSkipValueCheck)
            mLayout->startAnimCloseImpl_(false, true);
    }
}

void MainStaminaGaugePart::init(sead::Heap* heap, eui::LayoutEx* layout) {
    StaminaGaugePart::init(heap, layout);
    if (mLayout) {
        mBornAnim = mLayout->tryCreateAnimatorAuto("Born", false);
        if (mBornAnim)
            mBornAnim->StopAtMin();
        mDeadAnim = mLayout->tryCreateAnimatorAuto("Dead", false);
        if (mDeadAnim)
            mDeadAnim->StopAtMax();
    }
    resetDurationTimerToEnd(&mFullTimer);
}

f32 MainStaminaGaugePart::getValue() const {
    return getUiStamina();
}

f32 MainStaminaGaugePart::getMaxValue() const {
    return getUiStaminaMax();
}

f32 MainStaminaGaugePart::getGaugeRange() const {
    return 3000.0f;
}

// NON_MATCHING: the compiler branches at both clamp bounds instead of using conditional
// selects. Both comparisons are ordered, so a NaN rate passes through unchanged.
f32 MainStaminaGaugePart::calcSizeAnimRate(f32 max_value) const {
    return sead::Mathf::clamp((max_value - 1000.0f) / 2000.0f, 0.0f, 1.0f);
}

bool MainStaminaGaugePart::isTimerActive() {
    return !isDurationTimerFinished(&mFullTimer);
}

}  // namespace uking::ui
