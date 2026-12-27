#include "Game/UI/uiScreenControllerWindow.h"

#include "KingSystem/System/UI/euiButtonGroup.h"

namespace uking::ui {

const char* ScreenControllerWindow::getLayoutName_() const {
    return "ControllerWindow_00";
}

void ScreenControllerWindow::onOpenEnd() {
    if (mCloseRequested) {
        close(static_cast<CloseOption>(-1));
        return;
    }
    if (mDeferListActivation)
        return;

    mButtonGroup->mFlags |= eui::ButtonGroup::Flag_InputEnabled;
    if (mControlButtonList)
        mControlButtonList->setActive(true);
}

void ScreenControllerWindow::onCloseStart() {
    mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;
    if (mControlButtonList)
        mControlButtonList->setActive(false);
}

}  // namespace uking::ui
