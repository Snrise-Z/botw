#include "Game/Actor/Action/actionEventControlRupeeUI.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

EventControlRupeeUI::EventControlRupeeUI(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventControlRupeeUI::~EventControlRupeeUI() = default;

bool EventControlRupeeUI::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventControlRupeeUI::loadParams_() {
    getDynamicParam(&mTargetValue_d, "TargetValue");
    getDynamicParam(&mIsAppear_d, "IsAppear");
}

bool EventControlRupeeUI::oneShot_() {
    if (*mIsAppear_d)
        uking::ui::rupeeScreenAppear(*mTargetValue_d);
    else
        uking::ui::rupeeScreenDisappear();
    return true;
}

}  // namespace uking::action
