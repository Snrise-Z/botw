#include "Game/Actor/Action/actionEventFade.h"

#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/uiScreenFadeDemo.h"

namespace uking::action {

ksys::ui::ScreenFadeDemo* getFadeDemoScreen() {
    auto* mgr = eui::ScreenMgr::instance();
    if (!mgr)
        return nullptr;

    return static_cast<ksys::ui::ScreenFadeDemo*>(
        sead::DynamicCast<ksys::ui::ScreenBaseEx>(mgr->getScreen(0x45)));
}

EventFade::EventFade(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventFade::~EventFade() = default;

bool EventFade::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventFade::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* screen = getFadeDemoScreen();
    if (!screen) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    switch (*mFrame_d) {
    case 0:
        screen->setState(1);
        break;
    case 1:
        screen->setState(0);
        break;
    case 2:
        screen->setState(2);
        break;
    default:
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    switch (*mColor_d) {
    case 0:
        screen->playColorAnimator(true);
        return;
    case 1:
        screen->playColorAnimator(false);
        return;
    default:
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }
}

void EventFade::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventFade::loadParams_() {
    getDynamicParam(&mFrame_d, "Frame");
    getDynamicParam(&mColor_d, "Color");
    getDynamicParam(&mDispMode_d, "DispMode");
}

void EventFade::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
