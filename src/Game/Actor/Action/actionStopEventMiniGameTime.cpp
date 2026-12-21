#include "Game/Actor/Action/actionStopEventMiniGameTime.h"

#include "KingSystem/Game/gameMiniGameTimerMgr.h"

namespace uking::action {

StopEventMiniGameTime::StopEventMiniGameTime(const InitArg& arg) : ksys::act::ai::Action(arg) {}

StopEventMiniGameTime::~StopEventMiniGameTime() = default;

bool StopEventMiniGameTime::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// The mini-game timer's mode is set to 2 (finished) to stop the timer.
bool StopEventMiniGameTime::oneShot_() {
    ksys::game::MiniGameTimerMgr::instance()->setMode(2);
    return true;
}

void StopEventMiniGameTime::loadParams_() {}

}  // namespace uking::action
