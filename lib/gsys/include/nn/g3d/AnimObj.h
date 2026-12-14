#pragma once

#include <basis/seadTypes.h>

#include "nn/g3d/AnimFrameCtrl.h"

namespace nn::g3d {

/// Partial model of a g3d animation object. Only the members used by gsys are declared.
class AnimObj {
public:
    u8 _00[8];                  // 0x00
    AnimFrameCtrl* mFrameCtrl;  // 0x08
};

}  // namespace nn::g3d
