#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Manages field BGM playback for the current stage and game state.
class BgmCtrl {
    SEAD_SINGLETON_DISPOSER(BgmCtrl)

public:
    BgmCtrl();
    virtual ~BgmCtrl();

private:
    u8 mFlags = 0;  // 0x28
};
KSYS_CHECK_SIZE_NX150(BgmCtrl, 0x30);

}  // namespace uking
