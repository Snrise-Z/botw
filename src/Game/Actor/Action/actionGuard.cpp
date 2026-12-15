#include "Game/Actor/Action/actionGuard.h"

namespace uking::action {

Guard::Guard(const InitArg& arg) : KnockBackHitImpactForce(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits an
// extra vtable-pointer store and tail-calls the base destructor instead of folding it;
// the destruction performed is identical.
Guard::~Guard() {
    asm("");
}

void Guard::enter_(ksys::act::ai::InlineParamPack* params) {
    KnockBackHitImpactForce::enter_(params);
}

void Guard::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
    getStaticParam(&mRotSubsAngRate_s, "RotSubsAngRate");
}

void Guard::calc_() {
    KnockBackHitImpactForce::calc_();
}

}  // namespace uking::action
