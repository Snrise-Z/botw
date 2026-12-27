#include "Game/Actor/AI/behaviorSetEnemyChemicalPower.h"

#include "Game/Actor/actActorUtil.h"

namespace uking::behavior {

SetEnemyChemicalPower::SetEnemyChemicalPower(const InitArg& arg) : SetChemicalPowerBase(arg) {}

SetEnemyChemicalPower::~SetEnemyChemicalPower() = default;

bool SetEnemyChemicalPower::init_(sead::Heap* heap) {
    return SetChemicalPowerBase::init_(heap);
}

void SetEnemyChemicalPower::enter() {
    SetChemicalPowerBase::enter();
}

void SetEnemyChemicalPower::calc() {
    SetChemicalPowerBase::calc();
}

void SetEnemyChemicalPower::leave() {
    SetChemicalPowerBase::leave();
}

void SetEnemyChemicalPower::loadParams() {
    SetChemicalPowerBase::loadParams();
}

void SetEnemyChemicalPower::setChemicalPowerEnabled(bool enabled) {
    if (enabled)
        uking::act::enableAllChemicalPowers(mActor);
    else
        uking::act::disableAllChemicalPowers(mActor);
}

}  // namespace uking::behavior
