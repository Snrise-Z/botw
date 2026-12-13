#include "Game/Actor/Action/actionHorseRideOneTimeASPlay.h"

namespace uking::action {

HorseRideOneTimeASPlay::HorseRideOneTimeASPlay(const InitArg& arg) : HorseRideBase(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
HorseRideOneTimeASPlay::~HorseRideOneTimeASPlay() {
    mASName_s.~SafeStringBase();
}

bool HorseRideOneTimeASPlay::init_(sead::Heap* heap) {
    return HorseRideBase::init_(heap);
}

void HorseRideOneTimeASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideBase::enter_(params);
    setASAndSyncSecondSlot(this, mASName_s.cstr(), *mIgnoreSameAS_s);
}

void HorseRideOneTimeASPlay::leave_() {
    HorseRideBase::leave_();
}

void HorseRideOneTimeASPlay::loadParams_() {
    HorseRideBase::loadParams_();
    getStaticParam(&mIgnoreSameAS_s, "IgnoreSameAS");
    getStaticParam(&mASName_s, "ASName");
}

void HorseRideOneTimeASPlay::calc_() {
    HorseRideBase::calc_();
    if (isFinishedParamAS(this))
        setFinished();
}

}  // namespace uking::action
