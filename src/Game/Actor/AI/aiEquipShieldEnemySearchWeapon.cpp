#include "Game/Actor/AI/aiEquipShieldEnemySearchWeapon.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

EquipShieldEnemySearchWeapon::EquipShieldEnemySearchWeapon(const InitArg& arg) : EnemySearch(arg) {}

EquipShieldEnemySearchWeapon::~EquipShieldEnemySearchWeapon() = default;

void EquipShieldEnemySearchWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsLookingAround = false;
    EnemySearch::enter_(params);
}

void EquipShieldEnemySearchWeapon::calc_() {
    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("盾捨て")) {
            changeToLookAround();
            return;
        }
    }

    if (!mIsLookingAround) {
        EnemySearch::calc_();
        return;
    }

    child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("見まわす"))
            setFinished();
    }
}

void EquipShieldEnemySearchWeapon::leave_() {
    EnemySearch::leave_();
}

void EquipShieldEnemySearchWeapon::loadParams_() {
    EnemySearch::loadParams_();
}

void EquipShieldEnemySearchWeapon::onNoWeaponFound() {
    if (isCurrentChild("盾捨て"))
        EnemySearch::onNoWeaponFound();
    else
        changeChild("盾捨て");
}

void EquipShieldEnemySearchWeapon::changeToLookAround() {
    if (isCurrentChild("見まわす")) {
        EnemySearch::changeToLookAround();
        return;
    }

    mIsLookingAround = true;
    NavMove::changeToLookAround();
}

bool EquipShieldEnemySearchWeapon::canEquipWeapon(const ksys::act::BaseProcLink& link) {
    auto* actor = sead::DynamicCast<ksys::act::Actor>(link.getProc(nullptr, nullptr));
    auto* weapon = sead::DynamicCast<uking::act::Weapon>(actor);
    if (!weapon)
        return false;
    return weapon->isSmallSword();
}

}  // namespace uking::ai
