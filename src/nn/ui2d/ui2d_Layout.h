#pragma once

// nn::ui2d::Layout is declared by the SDK; this header forwards to it so that the nnware spelling
// that the decompiled UI code includes keeps working without redefining the class.

#include <nn/ui2d/Layout.h>

namespace nn::ui2d {

/// nn::ui2d::Layout keeps its width and height private, but the decompiled capture code reads them
/// when it scales a pane down to the render target. This view exposes those two members.
struct LayoutSizeView {
    u8 _0[0x28];  // 0x00
    f32 mWidth;   // 0x28
    f32 mHeight;  // 0x2c
};

}  // namespace nn::ui2d
