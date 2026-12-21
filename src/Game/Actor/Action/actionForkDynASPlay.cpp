#include "Game/Actor/Action/actionForkDynASPlay.h"

namespace uking::action {

ForkDynASPlay::ForkDynASPlay(const InitArg& arg) : ForkASPlayBase(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
ForkDynASPlay::~ForkDynASPlay() {
    mDynASKey_d.~SafeStringBase();
}

bool ForkDynASPlay::init_(sead::Heap* heap) {
    return ForkASPlayBase::init_(heap);
}

void ForkDynASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkASPlayBase::enter_(params);
}

void ForkDynASPlay::leave_() {
    ForkASPlayBase::leave_();
}

void ForkDynASPlay::loadParams_() {
    ForkASPlayBase::loadParams_();
    getDynamicParam(&mDynASKey_d, "DynASKey");
}

const char* ForkDynASPlay::getASName() {
    return mDynASKey_d.cstr();
}

void ForkDynASPlay::calc_() {
    ForkASPlayBase::calc_();
}

}  // namespace uking::action
