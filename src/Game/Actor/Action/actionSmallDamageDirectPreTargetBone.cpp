#include "Game/Actor/Action/actionSmallDamageDirectPreTargetBone.h"

namespace uking::action {

SmallDamageDirectPreTargetBone::SmallDamageDirectPreTargetBone(const InitArg& arg)
    : SmallDamage(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits an
// extra vtable-pointer store and tail-calls the base destructor instead of folding it;
// the destruction performed is identical.
SmallDamageDirectPreTargetBone::~SmallDamageDirectPreTargetBone() {
    asm("");
}

void SmallDamageDirectPreTargetBone::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
    getStaticParam(&mPreTargetBone_s, "PreTargetBone");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mIsSetHitPosSelecter_s, "IsSetHitPosSelecter");
}

}  // namespace uking::action
