#include "Game/Actor/AI/aiWeaponRangeKindSelect.h"
#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

WeaponRangeKindSelect::WeaponRangeKindSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool WeaponRangeKindSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WeaponRangeKindSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isUnarmed(mActor)) {
        changeChild("素手", params);
        return;
    }

    switch (getEquippedWeaponTypeBySlot(mActor, *mWeaponIdx_s)) {
    case 3:
        changeChild("遠隔武器", params);
        break;
    case -1:
        changeChild("非武器装備", params);
        break;
    default:
        changeChild("近接武器", params);
        break;
    }
}

void WeaponRangeKindSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WeaponRangeKindSelect::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

}  // namespace uking::ai
