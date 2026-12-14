#pragma once

#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The pose and lens setup of a camera: where it is, what it looks at and the projection
/// parameters. Used both for the camera's control state and for the saved camera states of
/// the event camera actions.
struct CameraState {
    CameraState();

    // 0x00
    sead::Vector3f mPos;
    // 0x0c
    sead::Vector3f mAt;
    // 0x18
    sead::Vector3f mUp;
    // 0x24
    f32 mFovy;
    // 0x28
    f32 mTwist;
    // 0x2c
    f32 mAspect;
    // 0x30
    f32 mNear;
    // 0x34
    f32 mFar;
};

KSYS_CHECK_SIZE_NX150(CameraState, 0x38);

}  // namespace uking::act
