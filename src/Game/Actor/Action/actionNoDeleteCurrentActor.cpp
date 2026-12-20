#include "Game/Actor/Action/actionNoDeleteCurrentActor.h"

#include "KingSystem/Event/evtManager.h"

namespace uking::action {

NoDeleteCurrentActor::NoDeleteCurrentActor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NoDeleteCurrentActor::~NoDeleteCurrentActor() = default;

bool NoDeleteCurrentActor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool NoDeleteCurrentActor::oneShot_() {
    if (auto* mgr = ksys::evt::Manager::instance())
        mgr->setNoDeleteCurrentActor(true);

    return true;
}

void NoDeleteCurrentActor::loadParams_() {}

}  // namespace uking::action
