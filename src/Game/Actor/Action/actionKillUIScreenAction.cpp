#include "Game/Actor/Action/actionKillUIScreenAction.h"

#include "KingSystem/System/UI/UI.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::action {

KillUIScreenAction::KillUIScreenAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

KillUIScreenAction::~KillUIScreenAction() = default;

bool KillUIScreenAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool KillUIScreenAction::oneShot_() {
    const s32 idx = ksys::ui::getScreenIdxByName(mScreenName_d.cstr());
    if (idx != 99) {
        if (eui::Screen* screen = eui::ScreenMgr::instance()->getScreen(idx))
            screen->close(static_cast<eui::Screen::CloseOption>(-4));
    }
    return true;
}

void KillUIScreenAction::loadParams_() {
    getDynamicParam(&mScreenName_d, "ScreenName");
}

}  // namespace uking::action
