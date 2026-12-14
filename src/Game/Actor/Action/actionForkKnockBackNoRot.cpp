#include "Game/Actor/Action/actionForkKnockBackNoRot.h"

namespace uking::action {

ForkKnockBackNoRot::ForkKnockBackNoRot(const InitArg& arg) : SmallDamageBase(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits an
// extra vtable-pointer store and tail-calls the base destructor instead of folding it;
// the destruction performed is identical.
ForkKnockBackNoRot::~ForkKnockBackNoRot() {
    asm("");
}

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
