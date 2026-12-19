#include "Game/Actor/Action/actionAttackPartBindASController.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"

namespace uking::action {

AttackPartBindASController::AttackPartBindASController(ksys::act::ai::ActionBase* owner)
    : AttackASController(owner) {}

// NON_MATCHING: register allocation and instruction scheduling differ; the compiler keeps the
// attack request fields in a different order and needs one fewer callee-saved register. The
// values, the calls and the control flow are identical.
void AttackPartBindASController::enter(ksys::act::ai::InlineParamPack* params) {
    if (auto* combat_actor = sead::DynamicCast<uking::act::CombatActor>(getActor())) {
        if (auto* weapon = sead::DynamicCast<uking::act::Weapon>(
                combat_actor->getWeapons()->getEquippedWeapon(*mWeaponIdx))) {
            getActor()->getASList()->goLimpFromHeadShotMaybe(0x2c, weapon->getProfile(), 0);

            uking::act::Weapon::ActionRequest request;
            request.action = 1;
            uking::ai::requestEquippedWeaponAction(getActor(), *mWeaponIdx, request);
        }
    }

    AttackASController::enter(params);
}

void AttackPartBindASController::loadWeaponIdxParam() {
    loadDynamicIntParamHelper(this, &mWeaponIdx, sead::SafeString("DynWeaponIdx"));
}

s32 AttackPartBindASController::getASSlot() {
    return mASSlot;
}

bool AttackPartBindASController::checkAttackStartASEvent(const sead::SafeString& as_name) {
    auto* as_list = mOwner->getActor()->getASList();
    if (!as_list)
        return false;

    return as_list->invokeSequenceCallback(3, &as_name, mASSlot, 0,
                                           &ksys::as::getASEventForSecondSlot, 0, true);
}

bool AttackPartBindASController::checkAttackEndASEvent() {
    auto* as_list = mOwner->getActor()->getASList();
    if (!as_list)
        return false;

    return as_list->invokeSequenceCallback(3, nullptr, mASSlot, 0,
                                           &ksys::as::getASEventForThirdSlot, 0, true);
}

}  // namespace uking::action
