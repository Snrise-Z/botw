#pragma once

#include <basis/seadTypes.h>

#include "Game/Actor/Camera/actCameraPose.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A snapshot of the camera control state that can be saved and restored.
struct CameraSnapshotState {
    // 0x00
    u8 _0[0x38];
    // 0x38
    s32 mState;
    // 0x3c
    /// The camera pose saved in the snapshot.
    CameraPose mPose;
    // 0x84
    u8 _84[0x50];
    // 0xd4
    /// Camera state flags; bit 0 suspends the camera calculation.
    u32 mStateFlags;
    // 0xd8
    u8 _d8[0xf];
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
