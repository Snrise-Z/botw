#include "Game/Actor/AI/behaviorNeckBattleMode.h"

#include "KingSystem/ActorSystem/actBoneControlSpine.h"

namespace uking::behavior {

NeckBattleMode::NeckBattleMode(const InitArg& arg) : Behavior(arg) {}

NeckBattleMode::~NeckBattleMode() = default;

bool NeckBattleMode::init_(sead::Heap* heap) {
    return true;
}

void NeckBattleMode::enter() {
    if (auto* spine = ksys::act::getBoneControlSpine(mActor))
        spine->setBattleMode(true);
}

void NeckBattleMode::calc() {}

void NeckBattleMode::leave() {
    if (auto* spine = ksys::act::getBoneControlSpine(mActor))
        spine->setBattleMode(false);
}

void NeckBattleMode::loadParams() {}

}  // namespace uking::behavior
