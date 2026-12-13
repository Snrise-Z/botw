#include "Game/Actor/Action/actionGuardianMiniGuardBreak.h"

namespace uking::action {

GuardianMiniGuardBreak::GuardianMiniGuardBreak(const InitArg& arg) : GuardBreak(arg) {}

// NON_MATCHING: the compiler aliases the complete-object destructor to the base object
// destructor, so the vtable pointer is not written; the object is destroyed identically.
GuardianMiniGuardBreak::~GuardianMiniGuardBreak() = default;

void GuardianMiniGuardBreak::loadParams_() {
    GuardBreak::loadParams_();
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mGuardBreakASName_s, "GuardBreakASName");
    getStaticParam(&mOtherASName_s, "OtherASName");
}

// NON_MATCHING: the compiler schedules the setup of the playAS call arguments in a different
// order; the arguments and the calls themselves are the same.
void GuardianMiniGuardBreak::playGuardBreakAS() {
    auto* guard_break_as = &mGuardBreakASName_s;
    auto* other_as = &mOtherASName_s;

    playAS(guard_break_as->cstr(), false, 0, 0, -1.0);

    for (s32 i = 1; i < 4; ++i) {
        if (*mASSlot_s == i)
            playAS(guard_break_as->cstr(), false, i, 0, -1.0);
        else
            playAS(other_as->cstr(), true, i, 0, -1.0);
    }
}

s32 GuardianMiniGuardBreak::getDropWeaponIdx() const {
    return -1;
}

void GuardianMiniGuardBreak::onBeforeDropWeapon() {}

}  // namespace uking::action
