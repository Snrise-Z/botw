#include "Game/Actor/Action/actionGuardWithAS.h"

namespace uking::action {

GuardWithAS::GuardWithAS(const InitArg& arg) : Guard(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits an
// extra vtable-pointer store and tail-calls the base destructor instead of folding it;
// the destruction performed is identical.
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
