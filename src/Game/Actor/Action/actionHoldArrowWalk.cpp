#include "Game/Actor/Action/actionHoldArrowWalk.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

HoldArrowWalk::HoldArrowWalk(const InitArg& arg) : MoveBase(arg) {}

HoldArrowWalk::~HoldArrowWalk() = default;

void HoldArrowWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    MoveBase::enter_(params);

    playAS("BowBattleWalk", false, 0, 0, -1.0);

    auto* actor = mActor;
    const s32 weapon_idx = *mHoldWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 4;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

void HoldArrowWalk::leave_() {
    MoveBase::leave_();

    auto* actor = mActor;
    const s32 weapon_idx = *mHoldWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 5;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

void HoldArrowWalk::loadParams_() {
    MoveBase::loadParams_();
    getStaticParam(&mHoldWeaponIdx_s, "HoldWeaponIdx");
}

void HoldArrowWalk::calc_() {
    MoveBase::calc_();

    auto* actor = mActor;
    const s32 weapon_idx = *mHoldWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 4;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

f32 HoldArrowWalk::getObstacleCheckDist() {
    return 0.5f;
}

}  // namespace uking::action
