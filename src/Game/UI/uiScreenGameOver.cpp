#include "Game/UI/uiScreenGameOver.h"
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiButtonGroup.h"

namespace uking::ui {

namespace {
constexpr s32 cContinueButtonTag = 0x78;
constexpr s32 cExitButtonTag = 0x79;

void setButtonsActive(ScreenGameOver* screen, bool active) {
    if (auto* button = screen->getButtonGroup()->FindButtonByTag(cContinueButtonTag))
        button->SetActive(active);
    if (auto* button = screen->getButtonGroup()->FindButtonByTag(cExitButtonTag))
        button->SetActive(active);
}
}  // namespace

void ScreenGameOver::onCloseEnd() {
    mFinished = false;
    mResult = Result::Continue;
}

void ScreenGameOver::waitEnter() {
    if (!mFinished)
        setButtonsActive(this, true);
}

void ScreenGameOver::waitRun() {}

void ScreenGameOver::waitLeave() {
    if (!mFinished)
        setButtonsActive(this, false);
}

bool ScreenGameOver::isEnableControl() const {
    return true;
}

bool ScreenGameOver::waitReceiveMessage(const ksys::Message&) {
    return false;
}

}  // namespace uking::ui
