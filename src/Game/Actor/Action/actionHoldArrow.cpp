#include "Game/Actor/Action/actionHoldArrow.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

HoldArrow::HoldArrow(const InitArg& arg) : StopBase(arg) {}

void HoldArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS("ArrowDraw", false, 0, 0, -1.0f);

    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;

    {
        uking::act::Weapon::ActionRequest request;
        request.action = 4;
        uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
    }

    mFlags.set(Flag::Changeable);
}

void HoldArrow::leave_() {
    StopBase::leave_();

    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 5;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

void HoldArrow::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

void HoldArrow::calc_() {
    StopBase::calc_();

    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    uking::act::Weapon::ActionRequest request;
    request.action = 4;
    uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

bool HoldArrow::isChangeable() const {
    return true;
}

}  // namespace uking::action
