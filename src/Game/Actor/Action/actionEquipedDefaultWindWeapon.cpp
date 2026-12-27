#include "Game/Actor/Action/actionEquipedDefaultWindWeapon.h"

#include "Game/Actor/actWeapon.h"

namespace uking::action {

EquipedDefaultWindWeapon::EquipedDefaultWindWeapon(const InitArg& arg) : EquipedAction(arg) {}

bool EquipedDefaultWindWeapon::init_(sead::Heap* heap) {
    mHeap = heap;
    return true;
}

void EquipedDefaultWindWeapon::loadParams_() {
    EquipedAction::loadParams_();
    getStaticParam(&mWindRadius_s, "WindRadius");
    getStaticParam(&mWindRadiusLarge_s, "WindRadiusLarge");
    getStaticParam(&mWindSpeed_s, "WindSpeed");
    getStaticParam(&mWindSpeedLarge_s, "WindSpeedLarge");
    getStaticParam(&mWindSpeedRate1_s, "WindSpeedRate1");
    getStaticParam(&mWindSpeedRate2_s, "WindSpeedRate2");
    getStaticParam(&mWindSpeedRate3_s, "WindSpeedRate3");
    getStaticParam(&mWindLength_s, "WindLength");
    getStaticParam(&mCapsuleMaxSpeed_s, "CapsuleMaxSpeed");
    getStaticParam(&mWindReduceRate_s, "WindReduceRate");
    getStaticParam(&mWindReduceRateLarge_s, "WindReduceRateLarge");
    getStaticParam(&mWindFlyingDist_s, "WindFlyingDist");
    getStaticParam(&mWindFlyingDistLarge_s, "WindFlyingDistLarge");
    getStaticParam(&mWindFlyingDistRate1_s, "WindFlyingDistRate1");
    getStaticParam(&mWindFlyingDistRate2_s, "WindFlyingDistRate2");
    getStaticParam(&mWindFlyingDistRate3_s, "WindFlyingDistRate3");
}

void EquipedDefaultWindWeapon::calc_() {
    EquipedAction::calc_();
}

static bool usesAttackTarget(ksys::act::Actor* actor) {
    const auto* weapon = sead::DynamicCast<act::Weapon>(actor);
    return weapon && weapon->mAction == 9;
}

void EquipedDefaultWindWeapon::getAttackDir(sead::Vector3f* dir) const {
    if (!dir)
        return;
    auto* weapon = sead::DynamicCast<act::Weapon>(mActor);
    if (!weapon)
        return;
    const auto* parent = weapon->getParentActor();
    if (!parent)
        return;

    if (usesAttackTarget(mActor)) {
        *dir = weapon->getAttackDirMaybe();
        *dir -= weapon->getAttackPosMaybe();
        dir->normalize();
    } else {
        parent->getMtx().getBase(*dir, 2);
    }
}

void EquipedDefaultWindWeapon::getAttackPos(sead::Vector3f* pos) const {
    if (!pos)
        return;
    const auto* weapon = sead::DynamicCast<act::Weapon>(mActor);
    if (!weapon)
        return;

    if (usesAttackTarget(mActor))
        *pos = weapon->getAttackPosMaybe();
    else
        weapon->getMtx().getTranslation(*pos);
}

}  // namespace uking::action
