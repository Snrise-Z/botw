#include "Game/Actor/Action/actionForkWeaponAttack.h"

namespace uking::action {

ForkWeaponAttack::ForkWeaponAttack(const InitArg& arg) : ForkWeaponAttackBase(arg) {}

ForkWeaponAttack::~ForkWeaponAttack() = default;

void ForkWeaponAttack::loadParams_() {
    ForkWeaponAttackBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

s32 ForkWeaponAttack::getWeaponIdx() const {
    return *mWeaponIdx_s;
}

}  // namespace uking::action
