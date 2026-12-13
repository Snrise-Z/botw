#pragma once

#include <basis/seadTypes.h>

namespace uking::act {

/// A snapshot of the camera control state that can be saved and restored.
struct CameraSnapshotState {
    // 0x00
    u8 _0[0x38];
    // 0x38
    s32 mState;
};

}  // namespace uking::act
