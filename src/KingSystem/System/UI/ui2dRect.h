#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

/// A rectangle measured in pane coordinates.
struct Rect {
    f32 left;    // 0x00
    f32 top;     // 0x04
    f32 right;   // 0x08
    f32 bottom;  // 0x0c
};

}  // namespace nn::ui2d
