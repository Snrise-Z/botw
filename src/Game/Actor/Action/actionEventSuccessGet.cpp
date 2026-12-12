#include "Game/Actor/Action/actionEventSuccessGet.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

EventSuccessGet::EventSuccessGet(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventSuccessGet::~EventSuccessGet() = default;

bool EventSuccessGet::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventSuccessGet::loadParams_() {}

bool EventSuccessGet::oneShot_() {
    getActor()->emitDeadUpLifeZeroAndSetRevival();
    return true;
}

}  // namespace uking::action
