#include "Game/Actor/Action/actionHorseRideLookWait.h"

namespace uking::action {

HorseRideLookWait::HorseRideLookWait(const InitArg& arg) : HorseRideBase(arg) {}

// Destroying the member explicitly keeps the class non-trivially destructible; sead models
// SafeStringBase's destructor as trivial, so the compiler would otherwise drop the vtable
// pointer store from the destructor.
HorseRideLookWait::~HorseRideLookWait() {
    mASName_s.~SafeStringBase();
}

bool HorseRideLookWait::init_(sead::Heap* heap) {
    return HorseRideBase::init_(heap);
}

void HorseRideLookWait::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideBase::enter_(params);
    if (!mASName_s.isEmpty())
        setASAndSyncSecondSlot(this, mASName_s.cstr(), true);
    mFlags.set(Flag::Changeable);
}

void HorseRideLookWait::leave_() {
    clearBoneControlLookAtAndPosFlag(this);
    HorseRideBase::leave_();
}

void HorseRideLookWait::loadParams_() {
    HorseRideBase::loadParams_();
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void HorseRideLookWait::calc_() {
    HorseRideBase::calc_();
    setBoneControlLookAtPosFlag(this, mTargetPos_d);
}

}  // namespace uking::action
