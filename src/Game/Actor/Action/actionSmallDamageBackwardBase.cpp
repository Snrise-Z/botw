#include "Game/Actor/Action/actionSmallDamageBackwardBase.h"

namespace uking::action {

SmallDamageBackwardBase::SmallDamageBackwardBase(const InitArg& arg)
    : KnockBackHitImpactForce(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits an
// extra vtable-pointer store and tail-calls the base destructor instead of folding it;
// the destruction performed is identical.
SmallDamageBackwardBase::~SmallDamageBackwardBase() {
    asm("");
}

bool SmallDamageBackwardBase::init_(sead::Heap* heap) {
    return KnockBackHitImpactForce::init_(heap);
}

void SmallDamageBackwardBase::enter_(ksys::act::ai::InlineParamPack* params) {
    KnockBackHitImpactForce::enter_(params);
}

void SmallDamageBackwardBase::leave_() {
    KnockBackHitImpactForce::leave_();
}

void SmallDamageBackwardBase::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
}

void SmallDamageBackwardBase::calc_() {
    KnockBackHitImpactForce::calc_();
}

}  // namespace uking::action
