#include "Game/UI/uiMotorcycleGaugeParts.h"

#include <prim/seadSafeString.h>

namespace uking::ui {

// NON_MATCHING: codegen only: the same member initialisation and string copy are emitted, but
// the temporaries that hold the base members differ, which also reorders two independent stores.
MotorcycleGaugeParts::MotorcycleGaugeParts() {
    mAnimators.fill(nullptr);
}

void MotorcycleGaugeParts::setString(const sead::SafeString& str) {
    mName = str;
}

}  // namespace uking::ui
