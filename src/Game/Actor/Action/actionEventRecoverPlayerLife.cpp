#include "Game/Actor/Action/actionEventRecoverPlayerLife.h"

#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::action {

EventRecoverPlayerLife::EventRecoverPlayerLife(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventRecoverPlayerLife::~EventRecoverPlayerLife() = default;

bool EventRecoverPlayerLife::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventRecoverPlayerLife::loadParams_() {}

bool EventRecoverPlayerLife::oneShot_() {
    if (auto* info = uking::act::PlayerInfo::instance())
        info->recoverLife();
    return true;
}

}  // namespace uking::action
