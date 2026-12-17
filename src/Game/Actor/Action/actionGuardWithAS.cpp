#include "Game/Actor/Action/actionGuardWithAS.h"

namespace uking::action {

GuardWithAS::GuardWithAS(const InitArg& arg) : Guard(arg) {}

// NON_MATCHING: the compiler emits the vtable-pointer store and then tail-calls the base
// destructor. In the original the base destructors are defined inline, so the whole chain is
// folded into one tail call to ParamPack's destructor, while in this tree Guard's destructor is
// out-of-line and is tail-called instead. The destruction performed is identical.
GuardWithAS::~GuardWithAS() {
    asm("");
}

void GuardWithAS::playGuardShockAS() {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    if (*mASSlot_s != 0)
        playAS(mASName_s.cstr(), false, *mASSlot_s, 0, -1.0f);
}

void GuardWithAS::loadParams_() {
    Guard::loadParams_();
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mASName_s, "ASName");
}

}  // namespace uking::action
