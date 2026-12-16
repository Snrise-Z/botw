#include "Game/UI/uiMotorcycleGaugeParts.h"

#include <prim/seadSafeString.h>

namespace uking::ui {

// NON_MATCHING: codegen only: the member initialisation and the string copy are the same, but
// this build stores the (unchanged) vtable pointer a second time at the end of the constructor,
// and the registers holding the base members in the prologue and epilogue are allocated
// differently.
MotorcycleGaugeParts::MotorcycleGaugeParts() {
    mAnimators.fill(nullptr);
}

void MotorcycleGaugeParts::setString(const sead::SafeString& str) {
    mName = str;
}

}  // namespace uking::ui
