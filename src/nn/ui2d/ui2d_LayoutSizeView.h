#pragma once

#include <basis/seadTypes.h>
#include <nn/ui2d/ui2d_Types.h>

namespace nn::ui2d {

/// nn::ui2d::Layout keeps its size private, but the decompiled capture code reads it when it
/// scales a pane down to the render target. This view exposes that member.
struct LayoutSizeView {
    u8 _0[0x28];           // 0x00
    nn::ui2d::Size mSize;  // 0x28
};

}  // namespace nn::ui2d
