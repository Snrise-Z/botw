#include "Game/Actor/Action/actionEquipHornUseBase.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

EquipHornUseBase::EquipHornUseBase(const InitArg& arg) : TimeredASPlay(arg) {}

EquipHornUseBase::~EquipHornUseBase() = default;

bool EquipHornUseBase::init_(sead::Heap* heap) {
    return TimeredASPlay::init_(heap);
}

// NON_MATCHING: register allocation and instruction scheduling differ while filling in the
// ActionRequest; the behavior is the same.
void EquipHornUseBase::enter_(ksys::act::ai::InlineParamPack* params) {
    TimeredASPlay::enter_(params);

    uking::act::Weapon::ActionRequest request;
    request.action = 1;
    uking::ai::requestEquippedWeaponAction(mActor, *mWeaponIdx_s, request);

    mSignalTimer = *mSignalOnTime_s;
    mIsSignalOn = false;
}

// NON_MATCHING: register allocation and instruction scheduling differ while filling in the
// ActionRequest; the behavior is the same.
void EquipHornUseBase::leave_() {
    TimeredASPlay::leave_();

    uking::act::Weapon::ActionRequest request;
    request.action = 0;
    uking::ai::requestEquippedWeaponAction(mActor, *mWeaponIdx_s, request);
}

void EquipHornUseBase::loadParams_() {
    TimeredASPlay::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSignalOnTime_s, "SignalOnTime");
}

// NON_MATCHING: register allocation and instruction scheduling differ while filling in the
// ActionRequest; the behavior is the same.
void EquipHornUseBase::calc_() {
    TimeredASPlay::calc_();

    uking::act::Weapon::ActionRequest request;
    request.action = 1;
    uking::ai::requestEquippedWeaponAction(mActor, *mWeaponIdx_s, request);

    mIsSignalOn = false;
    if (mSignalTimer >= 0.0f) {
        ksys::Timer::update(&mSignalTimer, -1.0f);
        if (mSignalTimer <= 0.0f) {
            mActor->emitBasicSigOn();
            mIsSignalOn = true;
        }
    }
}

void EquipHornUseBase::onPreDelete() {
    mActor->emitBasicSigOff();
}

bool EquipHornUseBase::hasPreDeleteCb() {
    return true;
}

}  // namespace uking::action
