#include "KingSystem/Sound/Actor/Action/actionEventBgmStartAction.h"

#include "KingSystem/Sound/sndBgmEntryList.h"

namespace ksys::snd {

EventBgmStartAction::EventBgmStartAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventBgmStartAction::~EventBgmStartAction() = default;

bool EventBgmStartAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventBgmStartAction::loadParams_() {
    getDynamicParam(&mBgmName_d, "BgmName");
}

bool EventBgmStartAction::oneShot_() {
    getBgmEntryList()->start(mBgmName_d);
    return true;
}

}  // namespace ksys::snd
