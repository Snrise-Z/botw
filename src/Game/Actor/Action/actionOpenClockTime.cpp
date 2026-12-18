#include "Game/Actor/Action/actionOpenClockTime.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::action {

OpenClockTime::OpenClockTime(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OpenClockTime::~OpenClockTime() = default;

bool OpenClockTime::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenClockTime::loadParams_() {}

bool OpenClockTime::oneShot_() {
    ui::createAndLoadScreenIfNeededImpl(0x1c, nullptr);

    if (auto* screen = eui::ScreenMgr::instance()->getScreen(0x1c))
        screen->open(static_cast<eui::Screen::OpenOption>(1));

    return true;
}

}  // namespace uking::action
