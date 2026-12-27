#include "Game/Actor/AI/behaviorDisableSkipCalcCloth.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actLodState.h"

namespace uking::behavior {

DisableSkipCalcCloth::DisableSkipCalcCloth(const InitArg& arg) : Behavior(arg) {}

DisableSkipCalcCloth::~DisableSkipCalcCloth() = default;

bool DisableSkipCalcCloth::init_(sead::Heap*) {
    return true;
}

void DisableSkipCalcCloth::enter() {
    if (auto* lod = mActor->getLodState())
        lod->getFlags10().setBit(1);
}

void DisableSkipCalcCloth::calc() {}

void DisableSkipCalcCloth::leave() {
    if (auto* lod = mActor->getLodState())
        lod->getFlags10().resetBit(1);
}

void DisableSkipCalcCloth::loadParams() {}

}  // namespace uking::behavior
