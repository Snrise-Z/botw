#include "Game/Actor/Action/actionShockDynamicWeapon.h"

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

ShockDynamicWeapon::ShockDynamicWeapon(const InitArg& arg) : Shock(arg) {}

ShockDynamicWeapon::~ShockDynamicWeapon() = default;

void ShockDynamicWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    Shock::enter_(params);
    mHasDroppedWeapon = false;
}

void ShockDynamicWeapon::leave_() {
    if (!mHasDroppedWeapon)
        dropEquippedWeapon();

    Shock::leave_();
}

void ShockDynamicWeapon::loadParams_() {
    Shock::loadParams_();
    getDynamicParam(&mDropWeapon_d, "DropWeapon");
    getDynamicParam(&mDropDir_d, "DropDir");
}

void ShockDynamicWeapon::calc_() {
    Shock::calc_();

    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    if (as_list->invokeSequenceCallback(0x47, nullptr, *mASSlot_s, 0,
                                        &ksys::as::getASEventForFirstSlot, 0, true))
        dropEquippedWeapon();
}

bool ShockDynamicWeapon::canDropWeapon() {
    return mDropWeapon_d->hasProc();
}

void ShockDynamicWeapon::dropWeapon(const sead::Vector3f* pos) {}

// The drop direction is horizontal, so its y component is replaced by the vertical drop speed.
void ShockDynamicWeapon::dropEquippedWeapon() {
    auto* combat_actor = sead::DynamicCast<uking::act::CombatActor>(mActor);
    if (!combat_actor)
        return;

    const s32 num_weapons = combat_actor->getWeapons()->getNumSlots();
    sead::Vector3f drop_dir = *mDropDir_d;

    s32 weapon_idx = -1;
    for (s32 i = 0; i < num_weapons; ++i) {
        auto* weapon = combat_actor->getWeapons()->getEquippedWeapon(i);
        if (sead::DynamicCast<uking::act::Weapon>(weapon) && mDropWeapon_d->hasProcById(weapon)) {
            weapon_idx = i;
            break;
        }
    }

    if (weapon_idx < 0)
        return;

    drop_dir *= *mWeaponDropSpeedXZ_s;
    drop_dir.y = *mWeaponDropSpeedY_s;

    uking::ai::combatActorDropWeapon(mActor, &drop_dir, weapon_idx, true, false, nullptr, false);
    mHasDroppedWeapon = true;
}

}  // namespace uking::action
