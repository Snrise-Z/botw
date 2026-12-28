#include "Game/Actor/AI/behaviorSetIsCalcSkipProhibited.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actLodState.h"

namespace uking::behavior {

SetIsCalcSkipProhibited::SetIsCalcSkipProhibited(const InitArg& arg) : Behavior(arg) {}

SetIsCalcSkipProhibited::~SetIsCalcSkipProhibited() = default;

bool SetIsCalcSkipProhibited::init_(sead::Heap*) {
    return true;
}

void SetIsCalcSkipProhibited::enter() {
    if (auto* lod = mActor->getLodState())
        lod->getFlags10().set(0x40);
}

void SetIsCalcSkipProhibited::calc() {}

void SetIsCalcSkipProhibited::leave() {
    if (auto* lod = mActor->getLodState())
        lod->getFlags10().reset(0x40);
}

void SetIsCalcSkipProhibited::loadParams() {}

}  // namespace uking::behavior
