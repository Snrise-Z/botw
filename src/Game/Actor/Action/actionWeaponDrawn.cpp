#include "Game/Actor/Action/actionWeaponDrawn.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

WeaponDrawn::WeaponDrawn(const InitArg& arg) : OnetimeStopASPlay(arg) {}

WeaponDrawn::~WeaponDrawn() = default;

bool WeaponDrawn::init_(sead::Heap* heap) {
    return OnetimeStopASPlay::init_(heap);
}

void WeaponDrawn::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);
}

void WeaponDrawn::leave_() {
    OnetimeStopASPlay::leave_();
}

void WeaponDrawn::loadParams_() {
    OnetimeStopASPlay::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

void WeaponDrawn::calc_() {
    OnetimeStopASPlay::calc_();
    if (mActor->getASList()->invokeSequenceCallback(0x53, nullptr, 0, 0,
                                                    &ksys::as::getASEventForFirstSlot, 0, true))
        uking::ai::drawWeapon(mActor, *mWeaponIdx_s);
}

}  // namespace uking::action
