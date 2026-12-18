#include "Game/Actor/Action/actionJumpToTarget.h"

namespace uking::action {

JumpToTarget::JumpToTarget(const InitArg& arg) : JumpTo(arg) {}

// Empty asm barrier: without it the compiler folds the destructor into a tail call to the base
// destructor and drops the vtable pointer store that the original performs.
JumpToTarget::~JumpToTarget() {
    asm("");
}

bool JumpToTarget::init_(sead::Heap* heap) {
    return JumpTo::init_(heap);
}

void JumpToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    JumpTo::enter_(params);
}

void JumpToTarget::leave_() {
    JumpTo::leave_();
}

void JumpToTarget::loadParams_() {
    JumpTo::loadParams_();
    getStaticParam(&mPreJumpAS_s, "PreJumpAS");
    getStaticParam(&mJumpAS_s, "JumpAS");
    getStaticParam(&mLandAS_s, "LandAS");
}

void JumpToTarget::calc_() {
    JumpTo::calc_();
}

void JumpToTarget::playStartAS() {
    playAS(mPreJumpAS_s.cstr(), false, 0, 0, -1.0f);
}

void JumpToTarget::playJumpingAS() {
    playAS(mJumpAS_s.cstr(), false, 0, 0, -1.0f);
}

void JumpToTarget::playEndAS() {
    playAS(mLandAS_s.cstr(), false, 0, 0, -1.0f);
}

bool JumpToTarget::hasStartAS() {
    return !mPreJumpAS_s.isEmpty();
}

bool JumpToTarget::hasJumpingAS() {
    return !mJumpAS_s.isEmpty();
}

bool JumpToTarget::hasEndAS() {
    return !mLandAS_s.isEmpty();
}

}  // namespace uking::action
