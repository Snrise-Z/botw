#include "Game/Actor/Query/queryCheckFadeState.h"
#include <evfl/Query.h>
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/uiFade.h"
#include "KingSystem/System/UI/uiScreenFadeDemo.h"

namespace uking::query {

CheckFadeState::CheckFadeState(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckFadeState::~CheckFadeState() = default;

int CheckFadeState::doQuery() {
    auto* mgr = eui::ScreenMgr::instance();
    if (mgr == nullptr)
        return 0;

    if (*mFadeType == 0) {
        auto* screen = sead::DynamicCast<ksys::ui::ScreenFadeDemo>(mgr->getScreen(0x45));
        if (screen == nullptr)
            return 0;

        switch (*mState) {
        case 0:
            return screen->isOpened();
        case 1:
            return screen->isOpened() || screen->isOpening();
        case 2:
            return screen->isClosed();
        case 3:
            return screen->isClosed() || screen->isClosing();
        default:
            return 0;
        }
    }

    if (*mFadeType == 1) {
        auto* screen = sead::DynamicCast<ksys::ui::Fade>(mgr->getScreen(0x4e));
        if (screen == nullptr)
            return 0;

        switch (*mState) {
        case 0:
            return screen->isOpened();
        case 1:
            return screen->isOpened() || screen->isOpening();
        case 2:
            return screen->isClosed();
        case 3:
            return screen->isClosed() || screen->isClosing();
        default:
            return 0;
        }
    }

    return 0;
}

void CheckFadeState::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "FadeType");
    loadInt(arg.param_accessor, "State");
}

void CheckFadeState::loadParams() {
    getDynamicParam(&mFadeType, "FadeType");
    getDynamicParam(&mState, "State");
}

}  // namespace uking::query
