#include "Game/Actor/Action/actionForceSystemFadeOut.h"

#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/uiFade.h"

namespace uking::action {

ForceSystemFadeOut::ForceSystemFadeOut(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForceSystemFadeOut::~ForceSystemFadeOut() = default;

bool ForceSystemFadeOut::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForceSystemFadeOut::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* fade = sead::DynamicCast<ksys::ui::Fade>(eui::ScreenMgr::instance()->getScreen(0x4e));
    if (!fade)
        return;

    if (fade->isOpened() || fade->isOpening()) {
        fade->close(static_cast<eui::Screen::CloseOption>(-1));
        mIsWaitingForClose = true;
    } else {
        mIsWaitingForClose = false;
        setFinished();
    }
}

void ForceSystemFadeOut::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForceSystemFadeOut::loadParams_() {}

void ForceSystemFadeOut::calc_() {
    if (!mIsWaitingForClose) {
        setFinished();
        return;
    }

    if (auto* fade =
            sead::DynamicCast<ksys::ui::Fade>(eui::ScreenMgr::instance()->getScreen(0x4e))) {
        if (fade->isClosed())
            setFinished();
    }
}

}  // namespace uking::action
