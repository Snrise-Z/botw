#include "Game/Actor/AI/aiArrowChargeAndShoot.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"

namespace uking::ai {

ArrowChargeAndShoot::ArrowChargeAndShoot(const InitArg& arg) : SeqTwoAction(arg) {}

ArrowChargeAndShoot::~ArrowChargeAndShoot() = default;

bool ArrowChargeAndShoot::init_(sead::Heap* heap) {
    return SeqTwoAction::init_(heap);
}

void ArrowChargeAndShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqTwoAction::enter_(params);
}

void ArrowChargeAndShoot::calc_() {
    SeqTwoAction::calc_();
}

// NON_MATCHING: register allocation and scheduling differ. The compiler reloads the actor and the
// weapon index after building the ActionRequest instead of keeping them in callee-saved
// registers; the request contents and the call are identical.
void ArrowChargeAndShoot::leave_() {
    if (!uking::ai::isEquippedWeaponArrowNocked(mActor, *mWeaponIdx_s))
        return;

    uking::act::Weapon::ActionRequest request;
    request.action = 5;
    uking::ai::requestEquippedWeaponAction(mActor, *mWeaponIdx_s, request);
}

void ArrowChargeAndShoot::loadParams_() {
    SeqTwoAction::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

}  // namespace uking::ai
