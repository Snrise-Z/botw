#include "Game/Actor/Action/actionHorseRideAttack.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"

namespace uking::action {

HorseRideAttack::HorseRideAttack(const InitArg& arg) : HorseRideLookWait(arg) {}

HorseRideAttack::~HorseRideAttack() = default;

bool HorseRideAttack::init_(sead::Heap* heap) {
    return HorseRideLookWait::init_(heap);
}

void HorseRideAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideLookWait::enter_(params);
    mFlags.reset(Flag::Changeable);
    mIsAttackStarted = false;
}

// NON_MATCHING: the pending weapon data is placed in a different stack slot and its constant
// fields are stored in a different order; the values, the call and the control flow are identical.
void HorseRideAttack::leave_() {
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
    HorseRideLookWait::leave_();
}

void HorseRideAttack::loadParams_() {
    HorseRideLookWait::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
}

// NON_MATCHING: the temporary safe string and the pending weapon data are placed in different
// stack slots, so the stores and the actor/weapon index loads are scheduled differently; the
// values, the calls and the control flow are identical.
void HorseRideAttack::calc_() {
    if (uking::ai::hasEnemyPendingDamageHitMaybe(mActor)) {
        setFailed();
        return;
    }

    const f32 accept_range = uking::act::getWeaponJustAvoidAcceptRange(mActor, *mWeaponIdx_s);
    uking::ai::notifyPlayerJustAvoidOnAttackAS(mActor, 0, accept_range + *mJustAvoidSideDist_s,
                                               accept_range + *mJustAvoidBackDist_s,
                                               *mJustAvoidAngle_s);

    sead::SafeString as_name;
    if (uking::ai::checkASAttackEventStart(mActor, &as_name, 0, 0)) {
        // The first hit uses the normal attack event; follow-up hits use the continuation one.
        const s32 type = mIsAttackStarted ? 0x41 : 1;
        uking::ai::attackWithDirTypeString(mActor, *mWeaponIdx_s, type, &as_name, nullptr, 1, 1, 0,
                                           1, 1.0f, 1.0f);
        mIsAttackStarted = true;
    } else if (uking::ai::checkASAttackEventEnd(mActor, nullptr, 0, 0)) {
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

    if (isFinishedParamAS(this))
        setFinished();

    HorseRideLookWait::calc_();
}

}  // namespace uking::action
