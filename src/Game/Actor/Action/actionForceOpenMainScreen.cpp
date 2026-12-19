#include "Game/Actor/Action/actionForceOpenMainScreen.h"

#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::action {

ForceOpenMainScreen::ForceOpenMainScreen(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForceOpenMainScreen::~ForceOpenMainScreen() = default;

bool ForceOpenMainScreen::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ForceOpenMainScreen::oneShot_() {
    if (auto* screen = eui::ScreenMgr::instance()->getScreen(0x25)) {
        if (!screen->isOpening() && !screen->isOpened())
            screen->open(static_cast<eui::Screen::OpenOption>(1));
    }
    return true;
}

void ForceOpenMainScreen::loadParams_() {}

}  // namespace uking::action
