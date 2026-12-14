#pragma once

#include <basis/seadTypes.h>

#include "nn/g3d/AnimFrameCtrl.h"

namespace nn::g3d {

/// Partial model of a g3d animation object. Only the members used by gsys are declared.
class AnimObj {
public:
    /// How an animation binds to a model when only part of it is applied. The value is stored in
    /// two bits of the animation object's bind flags, so the game only uses the four modes below.
    enum BindFlag {
        BIND_FLAG_NONE = 0,
        BIND_FLAG_PARTIAL = 1,
        BIND_FLAG_ADD = 2,
        BIND_FLAG_ADD_PARTIAL = 3,
    };

    u8 _00[8];                  // 0x00
    AnimFrameCtrl* mFrameCtrl;  // 0x08
};

}  // namespace nn::g3d
