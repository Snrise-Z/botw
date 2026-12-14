#include "Game/Actor/Action/actionDieAnmKnockBack.h"

#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

DieAnmKnockBack::DieAnmKnockBack(const InitArg& arg) : SmallDamageBase(arg) {}

// NON_MATCHING: the base destructor is emitted as a separate call instead of being inlined into
// this one, so this destructor also stores its own vtable pointer.
// Empty asm barrier: it stops the compiler from proving the destructor trivial and folding it
// away, keeping the vtable pointer store that the original destructor performs.
DieAnmKnockBack::~DieAnmKnockBack() {
    asm("");
}

void DieAnmKnockBack::enter_(ksys::act::ai::InlineParamPack* params) {
    SmallDamageBase::enter_(params);

    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    act::disableAttClientsAndTgtBodyContact(getActor());

    if (*mIsDropWeapon_s) {
        sead::Vector3f drop_velocity = sead::Vector3f::ey;
        drop_velocity *= *mWeaponDropSpeedY_s;
        ai::dropAllWeapons(getActor(), &drop_velocity, true, false, nullptr, false);
    }
}

void DieAnmKnockBack::leave_() {
    SmallDamageBase::leave_();
}

void DieAnmKnockBack::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
    getStaticParam(&mIsDropWeapon_s, "IsDropWeapon");
    getStaticParam(&mASName_s, "ASName");
}

bool DieAnmKnockBack::isCancelledBySlowTime() {
    return false;
}

void DieAnmKnockBack::calc_() {
    SmallDamageBase::calc_();

    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
