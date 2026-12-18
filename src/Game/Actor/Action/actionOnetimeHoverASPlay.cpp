#include "Game/Actor/Action/actionOnetimeHoverASPlay.h"

namespace uking::action {

OnetimeHoverASPlay::OnetimeHoverASPlay(const InitArg& arg) : HoverBase(arg) {}

// Empty asm barrier: it stops the compiler from proving the destructor trivial and folding it
// away, keeping the vtable pointer store that the original destructor performs.
OnetimeHoverASPlay::~OnetimeHoverASPlay() {
    asm("");
}

bool OnetimeHoverASPlay::init_(sead::Heap* heap) {
    return HoverBase::init_(heap);
}

void OnetimeHoverASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    HoverBase::enter_(params);
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
    mFlags.reset(Flag::Changeable);
}

void OnetimeHoverASPlay::leave_() {
    HoverBase::leave_();
}

void OnetimeHoverASPlay::loadParams_() {
    HoverBase::loadParams_();
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASName_s, "ASName");
}

bool OnetimeHoverASPlay::isFinished() const {
    return isFinishedAS(0, 0);
}

void OnetimeHoverASPlay::calc_() {
    HoverBase::calc_();
    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
