#include "Game/Actor/Action/actionHoldArrowBackWalk.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

HoldArrowBackWalk::HoldArrowBackWalk(const InitArg& arg) : NormalBackWalk(arg) {}

void HoldArrowBackWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    NormalBackWalk::enter_(params);

    playAS("BowBackWalk", false, 0, 0, -1.0);

    auto* actor = mActor;
    const s32 weapon_idx = *mHoldWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 4;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

void HoldArrowBackWalk::leave_() {
    NormalBackWalk::leave_();

    auto* actor = mActor;
    const s32 weapon_idx = *mHoldWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 5;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

void HoldArrowBackWalk::loadParams_() {
    NormalBackWalk::loadParams_();
    getStaticParam(&mHoldWeaponIdx_s, "HoldWeaponIdx");
}

void HoldArrowBackWalk::calc_() {
    NormalBackWalk::calc_();

    auto* actor = mActor;
    const s32 weapon_idx = *mHoldWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 4;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

}  // namespace uking::action
