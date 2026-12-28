#include "Game/Actor/AI/aiWeaponSelector.h"
#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

WeaponSelector::WeaponSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool WeaponSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WeaponSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    if (getEquippedWeaponTypeBySlot(mActor, 0) != -1 ||
        isEquippedWeaponDrawnMaybe(mActor, findShieldSlotIndex(mActor))) {
        changeToEquippedWeaponChild(params);
    } else {
        changeChild("素手", params);
    }
}

void WeaponSelector::changeToEquippedWeaponChild(ksys::act::ai::InlineParamPack* params) {
    const bool has_shield = isEquippedWeaponDrawnMaybe(mActor, findShieldSlotIndex(mActor));
    const s32 weapon_type = getEquippedWeaponTypeBySlot(mActor, 0);
    if (has_shield) {
        if (weapon_type == 0)
            changeChild("剣盾装備", params);
        else
            changeChild("盾装備", params);
        return;
    }

    switch (weapon_type) {
    case 0:
        changeChild("剣装備", params);
        break;
    case 1:
        changeChild("大剣装備", params);
        break;
    case 2:
        changeChild("槍装備", params);
        break;
    case 3:
        changeChild("弓装備", params);
        break;
    default:
        changeChild("素手", params);
        break;
    }
}

void WeaponSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WeaponSelector::loadParams_() {}

}  // namespace uking::ai
