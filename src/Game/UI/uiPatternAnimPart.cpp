#include "Game/UI/uiPatternAnimPart.h"

namespace uking::ui {

PatternAnimPart::PatternAnimPart() = default;

PatternAnimPart::~PatternAnimPart() = default;

void PatternAnimPart::init(eui::UniteButton* button) {
    if (!button)
        return;

    mButton = button;
    mAnimator = button->getLayout()->createAnimatorAuto("Pattern", false);
}

void PatternAnimPart::setFrame(u32 frame) {
    if (mAnimator)
        mAnimator->Stop(f32(frame));
}

eui::LayoutEx* PatternAnimPart::getButtonLayout() const {
    if (!mButton)
        return nullptr;

    return mButton->getLayout();
}

// NON_MATCHING: the compiler zero-extends the ButtonType with a different instruction; the
// value and the call are identical.
void PatternAnimPart::setButtonType(u32 type) {
    if (mButton)
        mButton->SetButtonType(static_cast<eui::UniteButton::ButtonType>(type));
}

void PatternAnimPart::setButtonActive(bool active) {
    if (mButton)
        mButton->SetActive(active);
}

void PatternAnimPart::forceSetChecked(bool checked) {
    if (mButton)
        mButton->ForceSetChecked(checked);
}

}  // namespace uking::ui
