#include "Game/Actor/Action/actionEquipedWeaponChild.h"

#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

EquipedWeaponChild::EquipedWeaponChild(const InitArg& arg) : BindAction(arg) {}

void EquipedWeaponChild::enter_(ksys::act::ai::InlineParamPack* params) {
    BindAction::enter_(params);

    mSavedScale = mActor->getScale();

    sead::Vector3f scale;
    getScaleFromEnemyHeldBowParent(&scale);
    mActor->getScale() = scale;
}

void EquipedWeaponChild::leave_() {
    BindAction::leave_();
    mActor->getScale() = mSavedScale;
}

void EquipedWeaponChild::loadParams_() {
    BindAction::loadParams_();
    getStaticParam(&mIsChangeScale_s, "IsChangeScale");
}

void EquipedWeaponChild::playBindAS() {}

ksys::act::Actor* EquipedWeaponChild::getBindParentActor() {
    ksys::act::Actor* actor = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent());
    if (auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(actor))
        return weapon->getParentActor();
    return nullptr;
}

void EquipedWeaponChild::getScaleFromEnemyHeldBowParent(sead::Vector3f* scale) {
    if (*mIsChangeScale_s) {
        ksys::act::Actor* parent =
            sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent());
        if (auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(parent)) {
            if (weapon->isBow() && weapon->isHeldByEnemy()) {
                weapon->getScale(*scale);
                return;
            }
        }
    }

    *scale = sead::Vector3f::ones;
}

}  // namespace uking::action
