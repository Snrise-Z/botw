#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// A marker that the 3D main screen can show: its world position, the kind of marker and the id
/// the game uses to refer to it.
struct MainScreen3DMarker {
    sead::Vector3f mPos;  // 0x00
    u32 mType = 0;        // 0x0c
    /// The frame of the marker's "State" animation, as a fraction of its frame size.
    f32 mFrameRatio = 0;  // 0x10
    s32 mId = -1;         // 0x14
};
KSYS_CHECK_SIZE_NX150(MainScreen3DMarker, 0x18);

}  // namespace uking::ui
