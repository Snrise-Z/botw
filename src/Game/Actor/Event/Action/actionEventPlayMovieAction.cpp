#include "Game/Actor/Event/Action/actionEventPlayMovieAction.h"

namespace uking::action {

// NON_MATCHING: only instruction scheduling and register allocation differ; the buffer clear and
// the vtable stores of the skip-text member are ordered differently and the string terminator is
// kept in a different register. The values written are identical.
EventPlayMovieAction::EventPlayMovieAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventPlayMovieAction::~EventPlayMovieAction() = default;

bool EventPlayMovieAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventPlayMovieAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void EventPlayMovieAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventPlayMovieAction::loadParams_() {
    getDynamicParam(&mFileName_d, "FileName");
}

void EventPlayMovieAction::calc_() {
    if (isFinished() || isFailed())
        return;

    setFinished();
    mFlags.set(Flag::Changeable);
}

}  // namespace uking::action
