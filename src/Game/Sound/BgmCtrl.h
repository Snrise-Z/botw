#pragma once

#include <heap/seadDisposer.h>

namespace uking {

/// Manages field BGM playback for the current stage and game state.
class BgmCtrl {
    SEAD_SINGLETON_DISPOSER(BgmCtrl)

public:
    virtual ~BgmCtrl();

    // TODO: the rest of the class has not been decompiled yet.
};

}  // namespace uking
