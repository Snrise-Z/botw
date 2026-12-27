#include "KingSystem/Sound/Actor/Action/actionEventBgmStopAction.h"

#include "KingSystem/Sound/sndBgmEntryList.h"

namespace ksys::snd {

EventBgmStopAction::EventBgmStopAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventBgmStopAction::~EventBgmStopAction() = default;

bool EventBgmStopAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventBgmStopAction::loadParams_() {
    getDynamicParam(&mFadeSec_d, "FadeSec");
    getDynamicParam(&mBgmName_d, "BgmName");
}

bool EventBgmStopAction::oneShot_() {
    getBgmEntryList()->stop(mBgmName_d, *mFadeSec_d);
    return true;
}

}  // namespace ksys::snd
