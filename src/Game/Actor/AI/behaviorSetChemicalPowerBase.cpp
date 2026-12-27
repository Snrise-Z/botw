#include "Game/Actor/AI/behaviorSetChemicalPowerBase.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::behavior {

SetChemicalPowerBase::SetChemicalPowerBase(const InitArg& arg) : Behavior(arg) {}

SetChemicalPowerBase::~SetChemicalPowerBase() = default;

bool SetChemicalPowerBase::init_(sead::Heap* heap) {
    return true;
}

void SetChemicalPowerBase::enter() {
    if (auto* chemical = mActor->getChemicalStuff()) {
        if (*mIsOnOffensive)
            chemical->setElementEnabled(true);
        setChemicalPowerEnabled(*mIsSetOn);
    }
}

void SetChemicalPowerBase::calc() {}

void SetChemicalPowerBase::leave() {
    if (auto* chemical = mActor->getChemicalStuff()) {
        if (*mIsOnOffensive)
            chemical->setElementEnabled(false);
        setChemicalPowerEnabled(!*mIsSetOn);
    }
}

void SetChemicalPowerBase::loadParams() {
    getBool(&mIsSetOn, "IsSetOn");
    getBool(&mIsOnOffensive, "IsOnOffensive");
}

// SetChemicalOffensive only toggles the offensive state, not the element's power.
void SetChemicalPowerBase::setChemicalPowerEnabled(bool enabled) {}

}  // namespace uking::behavior
