#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A camera pose: the camera transformation together with the positions the talk camera looks
/// at. The same layout is used both for the camera's current pose and for the saved snapshot.
struct CameraPose {
    // 0x00
    sead::Matrix34f mMatrix;
    // 0x30
    sead::Vector3f mTargetPos;
    // 0x3c
    sead::Vector3f mTargetPosLow;
};

KSYS_CHECK_SIZE_NX150(CameraPose, 0x48);

}  // namespace uking::act
