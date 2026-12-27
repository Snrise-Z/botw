#include "Game/Event/eventEventPlayer.h"

#include "Game/Event/EventMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/System/AutoDim.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::event {

namespace {
constexpr s32 FadeDemoScreen = 0x45;
constexpr s32 FadeScreen = 0x4e;
}  // namespace

void EventPlayer::registerEventIfNeeded() {
    if (!(mFlags & Registered)) {
        EventMgr::instance()->registerEvent(mEvent);
        mFlags |= Registered;
    }
}

void EventPlayer::unregisterEventIfNeeded() {
    if (mFlags & Registered) {
        EventMgr::instance()->unregisterEvent(mEvent);
        mFlags &= ~Registered;
    }
}

void EventPlayer::setDemoIsPlayedFlag() {
    if (mEvent->getEventName().findIndex("Demo") != 0)
        return;
    sead::FixedSafeString<73> name;
    name.format("IsPlayed_%s", mEvent->getEventName().cstr());
    ksys::gdt::Manager::instance()->setBoolNoCheck(true, name);
}

void EventPlayer::resetFadeDemoScreen() {
    eui::ScreenMgr::instance()
        ->getScreen(FadeDemoScreen)
        ->open(static_cast<eui::Screen::OpenOption>(3));
    eui::ScreenMgr::instance()
        ->getScreen(FadeDemoScreen)
        ->close(static_cast<eui::Screen::CloseOption>(-1));
}

void EventPlayer::closeFadeDemoScreen() {
    eui::ScreenMgr::instance()
        ->getScreen(FadeDemoScreen)
        ->close(static_cast<eui::Screen::CloseOption>(-4));
}

void EventPlayer::closeFadeScreen() {
    eui::ScreenMgr::instance()
        ->getScreen(FadeScreen)
        ->close(static_cast<eui::Screen::CloseOption>(-4));
    uking::ui::closeFadeStatus();
}

bool EventPlayer::isFadeDemoScreenOpened() const {
    return eui::ScreenMgr::instance()->getScreen(FadeDemoScreen)->isOpened();
}

bool EventPlayer::isFadeScreenOpened() const {
    return eui::ScreenMgr::instance()->getScreen(FadeScreen)->isOpened();
}

bool EventPlayer::isFadeDemoScreenOpenedOrOpening() const {
    return eui::ScreenMgr::instance()->getScreen(FadeDemoScreen)->isOpening() ||
           isFadeDemoScreenOpened();
}

bool EventPlayer::isFadeScreenOpenedOrOpening() const {
    return eui::ScreenMgr::instance()->getScreen(FadeScreen)->isOpening() || isFadeScreenOpened();
}

bool EventPlayer::isFadeScreenClosed() const {
    return eui::ScreenMgr::instance()->getScreen(FadeScreen)->isClosed();
}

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
