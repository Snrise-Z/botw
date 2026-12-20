#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

/// A rectangle measured in pane coordinates. The vertical origin is the bottom of the text, so the
/// top edge is the smaller value. The copy constructor is user-provided because the original type
/// is not trivially copyable, which makes it returned through a caller-provided slot.
struct Rect {
    f32 left;    // 0x00
    f32 bottom;  // 0x04
    f32 right;   // 0x08
    f32 top;     // 0x0c

    Rect() = default;
    Rect(const Rect& other)
        : left(other.left), bottom(other.bottom), right(other.right), top(other.top) {}
};

}  // namespace nn::ui2d
