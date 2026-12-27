#include "Game/UI/uiScreenAmiiboWindow.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiButtonGroup.h"

namespace uking::ui {

void ScreenAmiiboWindow::onOpenStart() {
    mResult = Result::None;
    requestCapture_();
    registerController_();
    mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;
}

void ScreenAmiiboWindow::onButtonDownStart(eui::AnimButton* button) {
    if (mConfirmButton != button) {
        mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;
        return;
    }

    if (mConfirmationAnimator)
        mConfirmationAnimator->PlayAuto(1.0f);
    if (mCancelButton)
        mCancelButton->SetActive(false);
    if (mConfirmButton)
        mConfirmButton->SetActive(false);

    mAcceptPending = false;
    mCancelPending = false;
}

bool ScreenAmiiboWindow::isEnableControl() const {
    return true;
}

}  // namespace uking::ui
