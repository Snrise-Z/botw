#include "Game/Actor/Action/actionSubAnmSmallDamage.h"

namespace uking::action {

SubAnmSmallDamage::SubAnmSmallDamage(const InitArg& arg) : SmallDamage(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits a
// tail call to it instead of inlining the vtable-pointer store into this destructor; the
// destruction sequence is otherwise identical.
SubAnmSmallDamage::~SubAnmSmallDamage() = default;

bool SubAnmSmallDamage::init_(sead::Heap* heap) {
    return SmallDamage::init_(heap);
}

void SubAnmSmallDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    SmallDamage::enter_(params);
    playAS(mSubAS_s.cstr(), false, 0, *mSubASSlot_s, -1.0f);
}

void SubAnmSmallDamage::leave_() {
    if (!mLeaveSubAS_s.isEmpty())
        playAS(mLeaveSubAS_s.cstr(), false, 0, *mSubASSlot_s, -1.0f);
    SmallDamage::leave_();
}

void SubAnmSmallDamage::onImpactUpdated() {
    playAS(mSubAS_s.cstr(), false, 0, *mSubASSlot_s, -1.0f);
}

void SubAnmSmallDamage::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
    getStaticParam(&mSubASSlot_s, "SubASSlot");
    getStaticParam(&mSubAS_s, "SubAS");
    getStaticParam(&mLeaveSubAS_s, "LeaveSubAS");
}

void SubAnmSmallDamage::calc_() {
    SmallDamage::calc_();
}

}  // namespace uking::action
