#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

/// nn::ui2d::Layout keeps the name of the layout resource it was built from private, but the
/// decompiled gauge code reads it to name a control that was built from a layout's root pane.
/// This view exposes that member.
struct LayoutNameView {
    u8 _0[0x30];        // 0x00
    const char* mName;  // 0x30
};

}  // namespace nn::ui2d
