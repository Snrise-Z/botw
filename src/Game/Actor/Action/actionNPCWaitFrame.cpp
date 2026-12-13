#include "Game/Actor/Action/actionNPCWaitFrame.h"
#include <math/seadMathCalcCommon.h>

namespace uking::action {

// NON_MATCHING: the timer and pointer members are zeroed in a different order (the pointer first);
// the same three stores are emitted, codegen only.
NPCWaitFrame::NPCWaitFrame(const InitArg& arg) : NPCWait(arg) {}

NPCWaitFrame::~NPCWaitFrame() = default;

bool NPCWaitFrame::init_(sead::Heap* heap) {
    return NPCWait::init_(heap);
}

void NPCWaitFrame::enter_(ksys::act::ai::InlineParamPack* params) {
    NPCWait::enter_(params);
    mTimer.reset(*mWaitFrame_s);
}

void NPCWaitFrame::leave_() {
    NPCWait::leave_();
}

void NPCWaitFrame::loadParams_() {
    NPCWait::loadParams_();
    getStaticParam(&mWaitFrame_s, "WaitFrame");
}

void NPCWaitFrame::calc_() {
    NPCWait::calc_();
    if (mTimer.value <= sead::Mathf::epsilon())
        setFinished();
    else
        mTimer.update();
}

}  // namespace uking::action
