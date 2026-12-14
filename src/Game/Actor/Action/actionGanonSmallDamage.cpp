#include "Game/Actor/Action/actionGanonSmallDamage.h"

namespace uking::action {

GanonSmallDamage::GanonSmallDamage(const InitArg& arg) : SmallDamageBase(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits an
// extra vtable-pointer store and tail-calls the base destructor instead of folding it;
// the destruction performed is identical.
GanonSmallDamage::~GanonSmallDamage() {
    asm("");
}

bool GanonSmallDamage::init_(sead::Heap* heap) {
    return SmallDamageBase::init_(heap);
}

void GanonSmallDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    SmallDamageBase::enter_(params);
}

void GanonSmallDamage::leave_() {
    SmallDamageBase::leave_();
}

void GanonSmallDamage::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
    getStaticParam(&mUpAS_s, "UpAS");
    getStaticParam(&mAS_s, "AS");
}

void GanonSmallDamage::calc_() {
    SmallDamageBase::calc_();
}

}  // namespace uking::action
