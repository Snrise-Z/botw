#include "Game/Actor/Action/actionForkNoWeaponAttackBase.h"

namespace uking::action {

ForkNoWeaponAttackBase::ForkNoWeaponAttackBase(const InitArg& arg)
    : ForkAttackWithWeaponOrWithout(arg) {}

ForkNoWeaponAttackBase::~ForkNoWeaponAttackBase() = default;

bool ForkNoWeaponAttackBase::init_(sead::Heap* heap) {
    return ForkAttackWithWeaponOrWithout::init_(heap);
}

void ForkNoWeaponAttackBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkAttackWithWeaponOrWithout::enter_(params);
}

void ForkNoWeaponAttackBase::leave_() {
    ForkAttackWithWeaponOrWithout::leave_();
}

// NON_MATCHING: the compiler places the formatted-name string temporary in a different stack slot
// (which shifts the frame), so the parameter-name temporaries are addressed differently; the
// loaded parameters and the operations are the same.
void ForkNoWeaponAttackBase::loadParams_() {
    ForkAttackWithWeaponOrWithout::loadParams_();
    getStaticParam(&mIsImpulseLarge_s, "IsImpulseLarge");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mAttackPowerScale_s, "AttackPowerScale");
    getStaticParam(&mIsUseAttackParam_s, "IsUseAttackParam");

    sead::FixedSafeString<64> name;
    name.format("AtkBodyName%d", 1);
    getStaticParam(&mAtkBodyName1_s, name);
    name.format("AtkBodyName%d", 2);
    getStaticParam(&mAtkBodyName2_s, name);
    name.format("AtkBodyName%d", 3);
    getStaticParam(&mAtkBodyName3_s, name);

    getStaticParam(&mChmName1_s, "ChmName1");
}

void ForkNoWeaponAttackBase::calc_() {
    ForkAttackWithWeaponOrWithout::calc_();
}

}  // namespace uking::action
