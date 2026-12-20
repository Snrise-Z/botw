#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

/// The set of resources a layout is built from. The NintendoWare header only forward-declares the
/// type, so this game-tree header describes the font name table the layout building code reads.
struct BuildResSet {
    u8 _0[0x8];              // 0x00
    const void* mFontNames;  // 0x08
    u8 _10[0x8];             // 0x10
};

}  // namespace nn::ui2d
