#include "Game/Actor/Action/actionHoldArrowTurn.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

HoldArrowTurn::HoldArrowTurn(const InitArg& arg) : TurnBase(arg) {}

void HoldArrowTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    TurnBase::enter_(params);

    playAS("BowTurn", false, 0, 0, -1.0);

    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 4;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

void HoldArrowTurn::leave_() {
    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 5;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

void HoldArrowTurn::loadParams_() {
    if (!mActor->getParam())
        return;

    TurnBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

void HoldArrowTurn::calc_() {
    TurnBase::calc_();

    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 4;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

}  // namespace uking::action
