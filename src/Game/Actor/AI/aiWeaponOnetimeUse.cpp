#include "Game/Actor/AI/aiWeaponOnetimeUse.h"
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

WeaponOnetimeUse::WeaponOnetimeUse(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WeaponOnetimeUse::~WeaponOnetimeUse() = default;

bool WeaponOnetimeUse::isChangeable() const {
    return false;
}

bool WeaponOnetimeUse::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WeaponOnetimeUse::enter_(ksys::act::ai::InlineParamPack*) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("抜刀", &pack);
}

void WeaponOnetimeUse::leave_() {
    requestHoldWeapon(mActor, *mWeaponIdx_s);
}

// NON_MATCHING: the compiler computes the WeaponIdx destination after loading TargetPos,
// saving one register and using a smaller stack frame for the parameter names.
void WeaponOnetimeUse::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

}  // namespace uking::ai
