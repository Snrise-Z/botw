#include "Game/Actor/Action/actionNPCWaitDynAS.h"

namespace uking::action {

NPCWaitDynAS::NPCWaitDynAS(const InitArg& arg) : NPCWait(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
NPCWaitDynAS::~NPCWaitDynAS() {
    mDynASName_d.~SafeStringBase();
}

void NPCWaitDynAS::enter_(ksys::act::ai::InlineParamPack* params) {
    NPCWait::enter_(params);
}

void NPCWaitDynAS::loadParams_() {
    NPCWait::loadParams_();
    getDynamicParam(&mDynASName_d, "DynASName");
}

sead::SafeString* NPCWaitDynAS::getASName() {
    return &mDynASName_d;
}

}  // namespace uking::action
