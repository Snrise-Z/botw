#include "Game/Actor/Action/actionNoAtTackleMove.h"

namespace uking::action {

NoAtTackleMove::NoAtTackleMove(const InitArg& arg) : TackleMove(arg) {}

NoAtTackleMove::~NoAtTackleMove() {
    // Without an optimization barrier the compiler folds this destructor into the base
    // class's and drops the vtable pointer store; the original emits it.
    asm("");
}

bool NoAtTackleMove::init_(sead::Heap* heap) {
    return TackleMove::init_(heap);
}

void NoAtTackleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    TackleMove::enter_(params);
    playAS(mAS_s.cstr(), true, 0, 0, -1.0);
    mFlags.set(Flag::Changeable);
}

void NoAtTackleMove::leave_() {
    TackleMove::leave_();
}

void NoAtTackleMove::loadParams_() {
    TackleMove::loadParams_();
    getStaticParam(&mAS_s, "AS");
}

void NoAtTackleMove::calc_() {
    TackleMove::calc_();
}

void NoAtTackleMove::onReachTarget() {
    setFinished();
}

}  // namespace uking::action
