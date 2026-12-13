#include "Game/Actor/Action/actionSpinFlyAttack.h"

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

SpinFlyAttack::SpinFlyAttack(const InitArg& arg) : LinearFlyAttack(arg) {}

// NON_MATCHING: the compiler inlines the base destructor, folding its `this` adjustment into the
// vtable store (write-back addressing) and dropping the redundant store of the derived vtable; the
// destructor calls and their order are otherwise identical.
SpinFlyAttack::~SpinFlyAttack() = default;

bool SpinFlyAttack::init_(sead::Heap* heap) {
    return LinearFlyAttack::init_(heap);
}

void SpinFlyAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    LinearFlyAttack::enter_(params);
    mRotSpeedVFR.value = 0.0f;
    mRotSpeedVFR.prev_value = 0.0f;
}

void SpinFlyAttack::leave_() {
    LinearFlyAttack::leave_();
}

void SpinFlyAttack::loadParams_() {
    LinearFlyAttack::loadParams_();
    getStaticParam(&mRotSpeed_s, "RotSpeed");
}

void SpinFlyAttack::calc_() {
    mRotSpeedVFR.lerp(*mRotSpeed_s, 0.5f);
    mRotSpeedVFR.updateStats();
    LinearFlyAttack::calc_();
}

f32 SpinFlyAttack::getUpRotateSpeed() const {
    return *mRotSpeed_s;
}

// NON_MATCHING: the compiler keeps the normalised axis components in general-purpose registers
// across the sine/cosine calls instead of in floating-point registers, which changes the moves and
// the stack frame size; the computed direction is identical.
void SpinFlyAttack::getTargetUpDir(sead::Vector3f* out) const {
    sead::Vector3f axis = getActor()->getMtx().getBase(2);
    axis.normalize();

    sead::Vector3f base = getActor()->getMtx().getBase(1);
    base.normalize();

    sead::Matrix33f rot;
    rot.makeR(axis * mRotSpeedVFR.mean);
    base.mul(rot);
    *out = base;
}

}  // namespace uking::action
