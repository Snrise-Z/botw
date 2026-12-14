#pragma once

#include <basis/seadTypes.h>

#include "aal/ActiveSoundLimiter.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

/// Helpers for building active sound limiters.
class LimiterUtil {
public:
    /// Allocates and constructs the active sound limiter of @a type in @a heap.
    static ActiveSoundLimiter* createActiveSoundLimiter(ActiveSoundLimiterType type,
                                                        sead::Heap* heap);

    /// Returns the size of the largest active sound limiter implementation.
    static s32 getMaxActiveSoundLimiterSize();
};

}  // namespace aal
