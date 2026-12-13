#include "Game/Actor/Action/actionNPCWaitDynFrame.h"

namespace uking::action {

NPCWaitDynFrame::NPCWaitDynFrame(const InitArg& arg) : NPCWaitFrame(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
NPCWaitDynFrame::~NPCWaitDynFrame() {
    mDynASName_d.~SafeStringBase();
}

bool NPCWaitDynFrame::init_(sead::Heap* heap) {
    return NPCWaitFrame::init_(heap);
}

void NPCWaitDynFrame::enter_(ksys::act::ai::InlineParamPack* params) {
    NPCWaitFrame::enter_(params);
    mTimer.reset(*mDynWaitFrame_d);
}

void NPCWaitDynFrame::leave_() {
    NPCWaitFrame::leave_();
}

void NPCWaitDynFrame::loadParams_() {
    NPCWaitFrame::loadParams_();
    getDynamicParam(&mDynWaitFrame_d, "DynWaitFrame");
    getDynamicParam(&mDynASName_d, "DynASName");
}

sead::SafeString* NPCWaitDynFrame::getASName() {
    return &mDynASName_d;
}

void NPCWaitDynFrame::calc_() {
    NPCWaitFrame::calc_();
}

}  // namespace uking::action
