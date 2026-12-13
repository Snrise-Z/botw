#include "Game/Actor/Action/actionArrowChargeAndShoot.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

ArrowChargeAndShoot::ArrowChargeAndShoot(const InitArg& arg) : ShootArrow(arg) {}

// NON_MATCHING: clang folds the complete-object destructor into a tail call to the base destructor
// and drops the redundant vtable store that the original keeps, so the function is smaller; the
// base destructor installs the table and destroys every base subobject.
ArrowChargeAndShoot::~ArrowChargeAndShoot() = default;

bool ArrowChargeAndShoot::init_(sead::Heap* heap) {
    return ShootArrow::init_(heap);
}

void ArrowChargeAndShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ShootArrow::enter_(params);
}

// NON_MATCHING: register allocation differs (one fewer callee-saved register holds the request
// temporary) and the weapon index and actor are loaded after the request is built instead of
// before; the call and the request contents are identical.
void ArrowChargeAndShoot::leave_() {
    if (!uking::ai::isEquippedWeaponArrowNocked(mActor, *mWeaponIdx_s))
        return;

    uking::act::Weapon::ActionRequest request;
    request.action = 5;
    uking::ai::requestEquippedWeaponAction(mActor, *mWeaponIdx_s, request);
}

void ArrowChargeAndShoot::loadParams_() {
    ShootArrow::loadParams_();
}

// NON_MATCHING: same register allocation and scheduling difference as leave_().
void ArrowChargeAndShoot::calc_() {
    ShootArrow::calc_();

    if (!uking::ai::checkASTriggerEvent(mActor, 55, nullptr, 0, 0))
        return;

    uking::act::Weapon::ActionRequest request;
    request.action = 4;
    uking::ai::requestEquippedWeaponAction(mActor, *mWeaponIdx_s, request);
}

}  // namespace uking::action
