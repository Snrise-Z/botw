#include "Game/Actor/Action/actionForkKnockBackNoRot.h"

namespace uking::action {

ForkKnockBackNoRot::ForkKnockBackNoRot(const InitArg& arg) : SmallDamageBase(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits a
// tail call to it instead of inlining the vtable-pointer store into this destructor; the
// destruction sequence is otherwise identical.
ForkKnockBackNoRot::~ForkKnockBackNoRot() = default;

bool ForkKnockBackNoRot::init_(sead::Heap* heap) {
    return SmallDamageBase::init_(heap);
}

void ForkKnockBackNoRot::enter_(ksys::act::ai::InlineParamPack* params) {
    SmallDamageBase::enter_(params);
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

}  // namespace uking::action
