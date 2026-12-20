#include "Game/Actor/Action/actionSwimMove.h"

namespace uking::action {

SwimMove::SwimMove(const InitArg& arg) : SwimMoveBase(arg) {}

// NON_MATCHING: codegen only. SwimMoveBase's destructor is defined out of line, so this build
// emits a call to it instead of inlining it as the original does; the destruction order is
// identical.
SwimMove::~SwimMove() {}

bool SwimMove::init_(sead::Heap* heap) {
    return SwimMoveBase::init_(heap);
}

void SwimMove::enter_(ksys::act::ai::InlineParamPack* params) {
    SwimMoveBase::enter_(params);

    if (mASName_s.isEmpty())
        return;

    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

void SwimMove::leave_() {
    SwimMoveBase::leave_();
}

void SwimMove::loadParams_() {
    SwimMoveBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void SwimMove::calc_() {
    SwimMoveBase::calc_();
}

}  // namespace uking::action
