#include "Game/UI/uiIconAnimPart.h"

#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiUniteButton.h"

namespace uking::ui {

IconAnimPart::IconAnimPart() = default;

IconAnimPart::~IconAnimPart() = default;

void IconAnimPart::init(eui::UniteButton* button) {
    if (!button)
        return;

    mButton = button;
    mButton->SetActive(false);
    mAnimator = mButton->getLayout()->createAnimatorAuto("Icon", false);
}

void IconAnimPart::setFrame(u32 frame) {
    if (mAnimator)
        mAnimator->Stop(static_cast<f32>(frame));
}

void IconAnimPart::forceSetChecked(bool checked) {
    if (mButton)
        mButton->ForceSetChecked(checked);
}

bool IconAnimPart::isChecked() const {
    return mButton && mButton->isChecked();
}

void IconAnimPart::playDisableAnim(bool disable) {
    if (mButton)
        mButton->PlayDisableAnim(disable);
}

}  // namespace uking::ui
