#pragma once

#include <heap/seadDisposer.h>

namespace uking {

/// Manages the objects affected by the stasis rune.
class StasisMgr {
    SEAD_SINGLETON_DISPOSER(StasisMgr)

public:
    virtual ~StasisMgr();

    /// @return the remaining stasis cooldown as a ratio in [0, 1].
    f32 getCooldownRatio();
};

}  // namespace uking
