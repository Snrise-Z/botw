#include "Game/Actor/AI/behaviorSetChemicalOffensive.h"

namespace uking::behavior {

SetChemicalOffensive::SetChemicalOffensive(const InitArg& arg) : SetChemicalPowerBase(arg) {}

SetChemicalOffensive::~SetChemicalOffensive() = default;

bool SetChemicalOffensive::init_(sead::Heap* heap) {
    return SetChemicalPowerBase::init_(heap);
}

void SetChemicalOffensive::enter() {
    SetChemicalPowerBase::enter();
}

void SetChemicalOffensive::calc() {
    SetChemicalPowerBase::calc();
}

void SetChemicalOffensive::leave() {
    SetChemicalPowerBase::leave();
}

void SetChemicalOffensive::loadParams() {
    SetChemicalPowerBase::loadParams();
}

}  // namespace uking::behavior
