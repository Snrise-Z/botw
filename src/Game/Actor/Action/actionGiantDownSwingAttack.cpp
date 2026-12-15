#include "Game/Actor/Action/actionGiantDownSwingAttack.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"

namespace uking::action {

GiantDownSwingAttack::GiantDownSwingAttack(const InitArg& arg) : AttackWithAS(arg) {}

GiantDownSwingAttack::~GiantDownSwingAttack() = default;

bool GiantDownSwingAttack::init_(sead::Heap* heap) {
    return AttackWithAS::init_(heap);
}

void GiantDownSwingAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    AttackWithAS::enter_(params);
}

void GiantDownSwingAttack::leave_() {
    AttackWithAS::leave_();
}

void GiantDownSwingAttack::loadParams_() {
    AttackWithAS::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

void GiantDownSwingAttack::onAttackEventStart(const sead::SafeString& as_name) {
    // 12 requests a normal down-swing attack from the equipped weapon.
    uking::ai::attackWithDirTypeString(mActor, *mWeaponIdx_s, 12, &as_name, nullptr, 1, 1, 0, 1,
                                       1.0f, 1.0f);
}

// NON_MATCHING: the constant fields of the pending weapon data are emitted in a different
// order and merged into fewer stores, so the function is a few instructions shorter; the
// values written, the call and the control flow are identical.
void GiantDownSwingAttack::onAttackEventEnd() {
    ksys::act::WeaponBase::PendingData data;
    data.action = 1;
    data.action_arg = 0;
    data.value = 1.0f;
    data.rate = 1.0f;
    data.dir_type = -1;
    data.flag = false;
    data.attack_flag0 = 1;
    data.attack_flag1 = 1;
    data.attack_flag2 = 0;
    data.attack_flag3 = 1;
    data.attack_flag4 = false;

    uking::ai::setEquippedWeaponPendingData(mActor, *mWeaponIdx_s, &data);
}

void GiantDownSwingAttack::calc_() {
    AttackWithAS::calc_();
}

}  // namespace uking::action
