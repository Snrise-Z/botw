#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace uking::ai {

/// A hold event found in the actor's animation sequence.
struct ASHoldEvent {
    sead::SafeString mASName;
    f32 mDuration;
};

}  // namespace uking::ai
