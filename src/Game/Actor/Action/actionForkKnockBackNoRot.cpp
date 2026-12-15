#include "Game/Actor/Action/actionForkKnockBackNoRot.h"

namespace uking::action {

ForkKnockBackNoRot::ForkKnockBackNoRot(const InitArg& arg) : SmallDamageBase(arg) {}

// NON_MATCHING: the base destructor is out-of-line, so instead of folding the base-object
// destruction into this function the compiler keeps the vtable-pointer store separate and
// tail-calls the base destructor; the destruction performed is identical.
ForkKnockBackNoRot::~ForkKnockBackNoRot() {
    asm("");
}

bool ForkKnockBackNoRot::init_(sead::Heap* heap) {
    return SmallDamageBase::init_(heap);
}

void ForkKnockBackNoRot::enter_(ksys::act::ai::InlineParamPack* params) {
    SmallDamageBase::enter_(params);
    mFlags.set(Flag::Changeable);
}

void ForkKnockBackNoRot::leave_() {
    SmallDamageBase::leave_();
}

void ForkKnockBackNoRot::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
}

void ForkKnockBackNoRot::calc_() {
    SmallDamageBase::calc_();
}

bool ForkKnockBackNoRot::isImpactFinished() {
    return false;
}

}  // namespace uking::action
