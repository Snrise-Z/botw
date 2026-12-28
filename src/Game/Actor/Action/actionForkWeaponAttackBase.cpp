#include "Game/Actor/Action/actionForkWeaponAttackBase.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"

namespace uking::action {

ForkWeaponAttackBase::ForkWeaponAttackBase(const InitArg& arg)
    : ForkAttackWithWeaponOrWithout(arg) {}

ForkWeaponAttackBase::~ForkWeaponAttackBase() = default;

bool ForkWeaponAttackBase::init_(sead::Heap* heap) {
    return ForkAttackWithWeaponOrWithout::init_(heap);
}

void ForkWeaponAttackBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkAttackWithWeaponOrWithout::enter_(params);
    mFlags.set(Flag::Changeable);
    mIsAttackStarted = false;
}

void ForkWeaponAttackBase::leave_() {
    endAttack();
}

void ForkWeaponAttackBase::loadParams_() {
    ForkAttackWithWeaponOrWithout::loadParams_();
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mIsNoRod_s, "IsNoRod");
}

void ForkWeaponAttackBase::calc_() {
    ForkAttackWithWeaponOrWithout::calc_();
}

void ForkWeaponAttackBase::startAttack(s32 weapon_idx, f32 value, const sead::SafeString* direction,
                                       bool continuation) {
    auto* actor = mActor;
    const s32 flags = getAttackSensorAttrFlags(this);
    const auto start = [&](s32 attributes) {
        if (*mIsNoRod_s) {
            ai::startWeaponAttackWithDirMaybe(actor, weapon_idx, attributes, direction, nullptr, 1,
                                              value, 1.0f);
        } else {
            ai::attackWithDirTypeString(actor, weapon_idx, attributes, direction, nullptr, 1, 1, 0,
                                        1, value, 1.0f);
        }
    };
    if (continuation)
        start(flags | 0x40);
    else
        start(flags);
}

void ForkWeaponAttackBase::endAttack() {
    auto* actor = mActor;
    const s32 weapon_idx = getWeaponIdx();

    ksys::act::WeaponBase::PendingData data;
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
    data.action = 1;

    ai::setEquippedWeaponPendingData(actor, weapon_idx, &data);
}

s32 ForkWeaponAttackBase::getWeaponIdx() const {
    return 0;
}

}  // namespace uking::action
