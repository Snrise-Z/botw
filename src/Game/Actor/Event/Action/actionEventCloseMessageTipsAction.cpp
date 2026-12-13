#include "Game/Actor/Event/Action/actionEventCloseMessageTipsAction.h"
#include "KingSystem/System/UI/UI.h"

namespace uking::action {

EventCloseMessageTipsAction::EventCloseMessageTipsAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventCloseMessageTipsAction::~EventCloseMessageTipsAction() = default;

bool EventCloseMessageTipsAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: identical logic; clang keeps the singleton pointer in a different register and
// schedules its load after storing the action instead of before.
void EventCloseMessageTipsAction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (ksys::ui::UI::instance()) {
        ksys::ui::closeMessageTipsScreen();
        setFinished();
    } else {
        setFailed();
    }
    mFlags.set(Flag::Changeable);
}

void EventCloseMessageTipsAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventCloseMessageTipsAction::loadParams_() {}

void EventCloseMessageTipsAction::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
