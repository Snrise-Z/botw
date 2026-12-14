#include "Game/Actor/Action/actionDieAnmDropWeapon.h"

#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

DieAnmDropWeapon::DieAnmDropWeapon(const InitArg& arg) : DieAnm(arg) {}

// NON_MATCHING: the base destructor is emitted as a separate call instead of being inlined into
// this one, so this destructor also stores its own vtable pointer.
// Empty asm barrier: it stops the compiler from proving the destructor trivial and folding it
// away, keeping the vtable pointer store that the original destructor performs.
DieAnmDropWeapon::~DieAnmDropWeapon() {
    asm("");
}

void DieAnmDropWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    DieAnm::enter_(params);

    sead::Vector3f drop_velocity = sead::Vector3f::ey;
    drop_velocity *= *mWeaponDropSpeedY_s;
    ai::dropAllWeapons(getActor(), &drop_velocity, true, false, nullptr, false);
}

void DieAnmDropWeapon::loadParams_() {
    DieAnm::loadParams_();
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
}

}  // namespace uking::action
