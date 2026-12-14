#include "Game/Actor/Action/actionCapturedActKnockBack.h"

namespace uking::action {

CapturedActKnockBack::CapturedActKnockBack(const InitArg& arg) : SmallDamageBase(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits an
// extra vtable-pointer store and tail-calls the base destructor instead of folding it;
// the destruction performed is identical.
CapturedActKnockBack::~CapturedActKnockBack() {
    asm("");
}

bool CapturedActKnockBack::init_(sead::Heap* heap) {
    return SmallDamageBase::init_(heap);
}

void CapturedActKnockBack::enter_(ksys::act::ai::InlineParamPack* params) {
    SmallDamageBase::enter_(params);
}

void CapturedActKnockBack::leave_() {
    SmallDamageBase::leave_();
}

void CapturedActKnockBack::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
}

void CapturedActKnockBack::calc_() {
    SmallDamageBase::calc_();
}

}  // namespace uking::action
