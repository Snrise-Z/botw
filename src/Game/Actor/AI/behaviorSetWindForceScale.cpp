#include "Game/Actor/AI/behaviorSetWindForceScale.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Chemical/chmObject.h"

namespace uking::behavior {

SetWindForceScale::SetWindForceScale(const InitArg& arg) : Behavior(arg) {}

SetWindForceScale::~SetWindForceScale() = default;

bool SetWindForceScale::init_(sead::Heap*) {
    return true;
}

void SetWindForceScale::enter() {
    if (auto* object = mActor->getChemicalObject(0))
        object->setWindForceScale(*mWindScale);
}

void SetWindForceScale::calc() {}

void SetWindForceScale::leave() {}

void SetWindForceScale::loadParams() {
    getF32(&mWindScale, "WindScale");
}

}  // namespace uking::behavior
