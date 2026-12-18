#include "Game/Actor/Action/actionGoronHeroDescendentAppear.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

GoronHeroDescendentAppear::GoronHeroDescendentAppear(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

GoronHeroDescendentAppear::~GoronHeroDescendentAppear() = default;

bool GoronHeroDescendentAppear::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool GoronHeroDescendentAppear::oneShot_() {
    if (auto* cc = getActor()->getCharacterController()) {
        cc->setFixed(false);
        cc->setContactNone();
    }

    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
    return true;
}

void GoronHeroDescendentAppear::loadParams_() {}

}  // namespace uking::action
