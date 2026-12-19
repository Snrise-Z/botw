#include "Game/Actor/Action/actionResetChemicalStateNeutral.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::action {

ResetChemicalStateNeutral::ResetChemicalStateNeutral(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ResetChemicalStateNeutral::~ResetChemicalStateNeutral() = default;

bool ResetChemicalStateNeutral::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ResetChemicalStateNeutral::oneShot_() {
    if (auto* chemical = mActor->getChemicalStuff())
        chemical->reset();
    return true;
}

void ResetChemicalStateNeutral::loadParams_() {}

}  // namespace uking::action
