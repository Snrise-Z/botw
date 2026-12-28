#include "Game/Actor/AI/aiWeaponEquipEnemyWakeUp.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"

namespace uking::ai {

namespace {
act::Weapon* getSlotWeapon(act::Enemy* enemy, s32 index) {
    auto* proc = enemy->getWeaponSlotLink(index).getProc(nullptr, nullptr);
    return sead::DynamicCast<act::Weapon>(proc);
}
}  // namespace

WeaponEquipEnemyWakeUp::WeaponEquipEnemyWakeUp(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WeaponEquipEnemyWakeUp::~WeaponEquipEnemyWakeUp() = default;

bool WeaponEquipEnemyWakeUp::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WeaponEquipEnemyWakeUp::enter_(ksys::act::ai::InlineParamPack*) {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->addSearchedWeapon(getSlotWeapon(enemy, *mWeaponIdx_s));
    changeChild("起きる");
}

void WeaponEquipEnemyWakeUp::leave_() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        // The enemy's slot link and its currently equipped weapon can refer to different actors.
        enemy->removeSearchedWeapon(getSlotWeapon(enemy, *mWeaponIdx_s));
        enemy->removeSearchedWeapon(getEquippedWeaponByIdx(enemy, *mWeaponIdx_s));
    }
}

void WeaponEquipEnemyWakeUp::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mWeaponGetRange_s, "WeaponGetRange");
}

}  // namespace uking::ai
