#include "Game/Actor/Area/Action/actionAreaActionBase.h"

namespace uking::action {

AreaActionBase::AreaActionBase(const InitArg& arg)
    : ksys::act::ai::Action(arg), ActorObserver(this) {}

void AreaActionBase::enter_(ksys::act::ai::InlineParamPack* params) {
    enterAndResetContactLayersSent();
}

void AreaActionBase::calc_() {
    update();
}

bool AreaActionBase::handleMessage_(const ksys::Message& message) {
    return ActorObserverBase::handleMessage(&message);
}

}  // namespace uking::action
