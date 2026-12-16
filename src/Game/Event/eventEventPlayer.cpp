#include "Game/Event/eventEventPlayer.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/AutoDim.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::event {

void closeFadeAndFadeStatus() {
    eui::ScreenMgr::instance()->getScreen(0x4e)->open(static_cast<eui::Screen::OpenOption>(3));
    eui::ScreenMgr::instance()->getScreen(0x4e)->close(static_cast<eui::Screen::CloseOption>(-1));
    uking::ui::closeFadeStatus();
}

void setAutoDimEnabled(EventPlayer*, bool enabled) {
    if (auto* auto_dim = ksys::AutoDim::instance())
        auto_dim->setEnabled(enabled);
}

}  // namespace uking::event
