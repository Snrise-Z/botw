#include "Game/Actor/Action/actionGuardianMiniWait.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"

namespace uking::action {

GuardianMiniWait::GuardianMiniWait(const InitArg& arg) : Wait(arg) {}

GuardianMiniWait::~GuardianMiniWait() = default;

void GuardianMiniWait::enter_(ksys::act::ai::InlineParamPack* params) {
    Wait::enter_(params);
    playWeaponWaitAS();
}

void GuardianMiniWait::loadParams_() {
    WaitBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mASSlotRight_s, "ASSlotRight");
    getStaticParam(&mASSlotLeft_s, "ASSlotLeft");
    getStaticParam(&mASSlotBack_s, "ASSlotBack");
    getDynamicParam(&mDynRightWeaponIdx_d, "DynRightWeaponIdx");
    getDynamicParam(&mDynLeftWeaponIdx_d, "DynLeftWeaponIdx");
    getDynamicParam(&mDynBackWeaponIdx_d, "DynBackWeaponIdx");
}

void GuardianMiniWait::calc_() {
    WaitBase::calc_();
    changeASAndSyncFrame();
}

void GuardianMiniWait::changeASAndSyncFrame() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    if (!as_list->isASFinished(0, 0))
        return;

    const sead::SafeString& current_as_name = as_list->getCurrentASName(0, 0);
    if (current_as_name == mASName_s)
        return;

    as_list->startAnimationMaybe(-1.0f, -1.0f, mASName_s, 0, 0, true);

    // Carry the frame over from the animation that was playing before the restart.
    as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setFrame,
                                    as_list->getSequenceValue(1, 0, ksys::as::getSlotFrameRate, 0));
}

void GuardianMiniWait::playWeaponWaitAS() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    if (auto* combat_actor = sead::DynamicCast<uking::act::CombatActor>(mActor)) {
        const s32 weapon_idx = *mDynRightWeaponIdx_d;
        auto* weapon = combat_actor->getWeapons()->getEquippedWeapon(weapon_idx);
        if (auto* weapon_actor = sead::DynamicCast<uking::act::Weapon>(weapon))
            as_list->goLimpFromHeadShotMaybe(0x2c, weapon_actor->getProfile(), 0);
    }
    playAS(mASName_s.cstr(), true, *mASSlotRight_s, 0, -1.0f);

    if (auto* combat_actor = sead::DynamicCast<uking::act::CombatActor>(mActor)) {
        const s32 weapon_idx = *mDynLeftWeaponIdx_d;
        auto* weapon = combat_actor->getWeapons()->getEquippedWeapon(weapon_idx);
        if (auto* weapon_actor = sead::DynamicCast<uking::act::Weapon>(weapon))
            as_list->goLimpFromHeadShotMaybe(0x2c, weapon_actor->getProfile(), 0);
    }
    playAS(mASName_s.cstr(), true, *mASSlotLeft_s, 0, -1.0f);

    if (auto* combat_actor = sead::DynamicCast<uking::act::CombatActor>(mActor)) {
        const s32 weapon_idx = *mDynBackWeaponIdx_d;
        auto* weapon = combat_actor->getWeapons()->getEquippedWeapon(weapon_idx);
        if (auto* weapon_actor = sead::DynamicCast<uking::act::Weapon>(weapon))
            as_list->goLimpFromHeadShotMaybe(0x2c, weapon_actor->getProfile(), 0);
    }
    playAS(mASName_s.cstr(), true, *mASSlotBack_s, 0, -1.0f);
}

}  // namespace uking::action
