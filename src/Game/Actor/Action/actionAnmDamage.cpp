#include "Game/Actor/Action/actionAnmDamage.h"

namespace uking::action {

AnmDamage::AnmDamage(const InitArg& arg) : SmallDamageBase(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits a
// tail call to it instead of inlining the vtable-pointer store into this destructor; the
// destruction sequence is otherwise identical.
AnmDamage::~AnmDamage() = default;

bool AnmDamage::init_(sead::Heap* heap) {
    return SmallDamageBase::init_(heap);
}

void AnmDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    SmallDamageBase::enter_(params);
}

void AnmDamage::leave_() {
    SmallDamageBase::leave_();
}

void AnmDamage::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
    getStaticParam(&mAS_s, "AS");
}

void AnmDamage::calc_() {
    SmallDamageBase::calc_();
}

}  // namespace uking::action
