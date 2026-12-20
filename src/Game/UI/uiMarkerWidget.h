#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class AnimTransform;
}  // namespace nn::ui2d

namespace uking::ui {

/// One of the marker widgets the 3D main screen keeps around. The widget is what actually gets
/// placed over a marker; it is only filled in while the marker is displayed.
struct MarkerWidget {
    void* mFreeNext = nullptr;                          // 0x00, used by the widget pool's free list
    u64 _08 = 0;                                        // 0x08
    u64 _10 = 0;                                        // 0x10
    nn::ui2d::AnimTransform* mAnimTransform = nullptr;  // 0x18
    sead::Vector3f mPos;                                // 0x20
    f32 mDistance = 0;                                  // 0x2c
    u32 _30 = 0;                                        // 0x30
    /// The state the widget is currently in.
    s32 mState = 0;  // 0x34
    u32 _38 = 0;     // 0x38
    /// The id of the marker the widget displays, or -1 if it displays none.
    s32 mMarkerId = -1;  // 0x3c
};
KSYS_CHECK_SIZE_NX150(MarkerWidget, 0x40);

}  // namespace uking::ui
