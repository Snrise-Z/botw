#include "Game/Actor/Action/actionBecomeSpeaker.h"

#include "Game/Event/EventMgr.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BecomeSpeaker::BecomeSpeaker(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BecomeSpeaker::~BecomeSpeaker() = default;

bool BecomeSpeaker::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool BecomeSpeaker::oneShot_() {
    uking::event::EventMgr::instance()->setSpeaker(mActor);
    return true;
}

void BecomeSpeaker::loadParams_() {}

}  // namespace uking::action
