#include "Game/Actor/Action/actionEventChangeFadeColor.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/uiFade.h"

namespace uking::action {

EventChangeFadeColor::EventChangeFadeColor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventChangeFadeColor::~EventChangeFadeColor() = default;

bool EventChangeFadeColor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventChangeFadeColor::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);

    auto* fade = sead::DynamicCast<ksys::ui::Fade>(eui::ScreenMgr::instance()->getScreen(78));
    if (!fade)
        return;

    if (*mColor_d == 0)
        fade->startColorAnimator(true);
    else
        setFailed();
}

void EventChangeFadeColor::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventChangeFadeColor::loadParams_() {
    getDynamicParam(&mFrame_d, "Frame");
    getDynamicParam(&mColor_d, "Color");
}

void EventChangeFadeColor::calc_() {
    ksys::act::ai::Action::calc_();

    if (isFinished() || isFailed())
        return;
}

}  // namespace uking::action
