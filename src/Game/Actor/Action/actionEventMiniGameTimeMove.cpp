#include "Game/Actor/Action/actionEventMiniGameTimeMove.h"

namespace uking::ui {
/// Declared here because no UI header declares it yet.
void minigameScreenMove();
}  // namespace uking::ui

namespace uking::action {

EventMiniGameTimeMove::EventMiniGameTimeMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventMiniGameTimeMove::~EventMiniGameTimeMove() = default;

bool EventMiniGameTimeMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventMiniGameTimeMove::enter_(ksys::act::ai::InlineParamPack* params) {
    uking::ui::minigameScreenMove();
    setFinished();
}

void EventMiniGameTimeMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventMiniGameTimeMove::loadParams_() {}

void EventMiniGameTimeMove::calc_() {
    setFinished();
}

}  // namespace uking::action
