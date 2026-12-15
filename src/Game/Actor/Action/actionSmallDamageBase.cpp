#include "Game/Actor/Action/actionSmallDamageBase.h"

namespace uking::action {

SmallDamageBase::SmallDamageBase(const InitArg& arg) : KnockBackHitImpactForce(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits an
// extra vtable-pointer store and tail-calls the base destructor instead of folding it;
// the destruction performed is identical.
SmallDamageBase::~SmallDamageBase() {
    asm("");
}

void SmallDamageBase::enter_(ksys::act::ai::InlineParamPack* params) {
    KnockBackHitImpactForce::enter_(params);
}

void SmallDamageBase::calc_() {
    KnockBackHitImpactForce::calc_();
}

}  // namespace uking::action
