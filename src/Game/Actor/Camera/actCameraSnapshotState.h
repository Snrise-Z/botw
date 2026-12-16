#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A snapshot of the camera control state that can be saved and restored.
struct CameraSnapshotState {
    // 0x00
    u8 _0[0x38];
    // 0x38
    s32 mState;
    // 0x3c
    u8 _3c[0xab];
    // 0xe7
    // Counts the frames elapsed since the last camera event, saturating at 0xff.
    u8 mFramesSinceEvent;
    // 0xe8
    // Camera behaviour flags, e.g. which parts of the collision revision are enabled.
    u8 mFlags;
    // 0xe9
    u8 _e9[0x47];
};
KSYS_CHECK_SIZE_NX150(CameraSnapshotState, 0x130);

}  // namespace uking::act
