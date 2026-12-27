#include "Game/UI/uiScreenPauseMenuMantan.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiUIController.h"

namespace uking::ui {

static const sead::SafeString sLayoutName("PauseMenuMantan_00");
static const sead::SafeString sMessageSet("LayoutMsg/PauseMenuMantan_00");

s32 ScreenPauseMenuMantan::sResultChoice = NoChoice;

void ScreenPauseMenuMantan::openWithMode(s32 text_mode, s32 choice) {
    mConfirmChoice = choice;
    updateTextForMode(text_mode);
    if (auto* button = mButtonGroup->FindButtonByTag(CancelTag)) {
        eui::MessageString message;
        getMessage(sMessageSet, "0001", message);
        setWidgetString_0(button->getLayout(), "T_Btn_00", message);
    }
    updateButtonLabelForMode(ConfirmTag, mConfirmChoice);
    sResultChoice = NoChoice;
    open(static_cast<OpenOption>(1));
}

void ScreenPauseMenuMantan::updateTextForMode(s32 mode) {
    eui::MessageString message;
    switch (mode) {
    case 0:
        getMessage(sMessageSet, "0000", message);
        break;
    case 2:
        getMessage(sMessageSet, "0006", message);
        break;
    default:
        getMessage(sMessageSet, "0005", message);
        break;
    }
    setWidgetString_0(mLayout, "T_Text_00", message);
}

void ScreenPauseMenuMantan::updateButtonLabelForMode(s32 tag, s32 mode) {
    auto* button = mButtonGroup->FindButtonByTag(tag);
    if (!button)
        return;

    eui::MessageString message;
    switch (mode) {
    case 0:
        getMessage(sMessageSet, "0002", message);
        break;
    case 1:
        getMessage(sMessageSet, "0003", message);
        break;
    case 2:
        getMessage(sMessageSet, "0004", message);
        break;
    case 3:
        getMessage(sMessageSet, "0007", message);
        break;
    case CancelChoice:
        getMessage(sMessageSet, "0001", message);
        break;
    default:
        return;
    }
    setWidgetString_0(button->getLayout(), "T_Btn_00", message);
}

s32 ScreenPauseMenuMantan::takeResultChoice() {
    const s32 result = sResultChoice;
    sResultChoice = NoChoice;
    return result;
}

const char* ScreenPauseMenuMantan::getLayoutName_() const {
    return sLayoutName.cstr();
}

void ScreenPauseMenuMantan::initializeImpl(sead::Heap* heap) {
    mButtonGroup->SetDecisionButtons();
    mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;
}

void ScreenPauseMenuMantan::onUpdate() {
    if (!(mButtonGroup->mFlags & eui::ButtonGroup::Flag_InputEnabled) ||
        !(mFlags & Flag_CanCloseByBoxCursor) || !getActiveControlIfAny(this) || !mUIController ||
        !mUIController->isBoxCursorActive_())
        return;

    inactivateBoxCursor_();
    if (auto* button = mButtonGroup->FindButtonByTag(CancelTag))
        button->Down();
    else
        close(static_cast<CloseOption>(-1));
}

void ScreenPauseMenuMantan::onOpenStart() {
    setPrimaryBoxCursorNode_(findBoxCursorNodeByTag_(CancelTag));
}

void ScreenPauseMenuMantan::onOpenEnd() {
    mButtonGroup->mFlags |= eui::ButtonGroup::Flag_InputEnabled;
}

void ScreenPauseMenuMantan::onButtonDownStart(eui::AnimButton* button) {
    mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;
}

void ScreenPauseMenuMantan::onButtonDownEnd(eui::AnimButton* button) {
    switch (button->mTag) {
    case CancelTag:
        sResultChoice = CancelChoice;
        break;
    case ConfirmTag:
        sResultChoice = mConfirmChoice;
        break;
    }
    close(static_cast<CloseOption>(-1));
}

bool ScreenPauseMenuMantan::isEnableControl() const {
    return true;
}

}  // namespace uking::ui
