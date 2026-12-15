#pragma once

#include <nn/ui2d/ui2d_Pane.h>

namespace nn::ui2d {

/// The NintendoWare header keeps a pane's parent, child list, position, base position and
/// capture-request flag private, but the decompiled layout code reads and writes them directly.
/// This game-tree view exposes those members.
struct PaneView {
    u8 _00[0x18];               // 0x00
    Pane* mParent;              // 0x18
    Pane::PaneList mChildList;  // 0x20
    util::Float3 mPosition;     // 0x30
    u8 _3c[0x58 - 0x3c];        // 0x3c
    u8 mFlags;                  // 0x58
    u8 _59[0x5b - 0x59];        // 0x59
    u8 mBasePosition;           // 0x5b
    u8 _5c[0xdb - 0x5c];        // 0x5c
    u8 mRequestCapture;         // 0xdb
};

}  // namespace nn::ui2d
