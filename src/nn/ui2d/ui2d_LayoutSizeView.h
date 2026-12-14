#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

/// nn::ui2d::Layout keeps its width and height private, but the decompiled capture code reads them
/// when it scales a pane down to the render target. This view exposes those two members.
struct LayoutSizeView {
    u8 _0[0x28];  // 0x00
    f32 mWidth;   // 0x28
    f32 mHeight;  // 0x2c
};

/// nn::ui2d::Layout also keeps the name of the layout resource it was built from private; the
/// decompiled gauge code reads it to name a control that was built from a layout's root pane.
struct LayoutNameView {
    u8 _0[0x30];        // 0x00
    const char* mName;  // 0x30
};

}  // namespace nn::ui2d
