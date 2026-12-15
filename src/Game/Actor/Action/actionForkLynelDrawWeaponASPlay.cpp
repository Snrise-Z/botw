#include "Game/Actor/Action/actionForkLynelDrawWeaponASPlay.h"

#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkLynelDrawWeaponASPlay::ForkLynelDrawWeaponASPlay(const InitArg& arg)
    : ForkLynelDrawWeapon(arg) {}

ForkLynelDrawWeaponASPlay::~ForkLynelDrawWeaponASPlay() = default;

bool ForkLynelDrawWeaponASPlay::init_(sead::Heap* heap) {
    return ForkLynelDrawWeapon::init_(heap);
}

// NON_MATCHING: the addresses of the two call arguments are computed in the opposite order.
void ForkLynelDrawWeaponASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkLynelDrawWeapon::enter_(params);

    if (auto* rideable = mActor->getRideableUnchecked())
        uking::act::playASByName(&rideable->mASController, mASName_s);
}

void ForkLynelDrawWeaponASPlay::leave_() {
    ForkLynelDrawWeapon::leave_();
}

void ForkLynelDrawWeaponASPlay::loadParams_() {
    ForkLynelDrawWeapon::loadParams_();
}

void ForkLynelDrawWeaponASPlay::calc_() {
    ForkLynelDrawWeapon::calc_();
}

}  // namespace uking::action
