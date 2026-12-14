#include "Game/Actor/Action/actionSmallDamageDirectPreTargetBone.h"

namespace uking::action {

SmallDamageDirectPreTargetBone::SmallDamageDirectPreTargetBone(const InitArg& arg)
    : SmallDamage(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits a
// tail call to it instead of inlining the vtable-pointer store into this destructor; the
// destruction sequence is otherwise identical.
SmallDamageDirectPreTargetBone::~SmallDamageDirectPreTargetBone() = default;

void SmallDamageDirectPreTargetBone::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
    getStaticParam(&mPreTargetBone_s, "PreTargetBone");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mIsSetHitPosSelecter_s, "IsSetHitPosSelecter");
}

}  // namespace uking::action
