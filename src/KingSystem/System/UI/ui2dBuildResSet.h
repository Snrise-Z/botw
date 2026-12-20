#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/ui2dFontNameTable.h"

// Declaration for the (not yet decompiled) nn::ui2d build resource set used by the UI code.
// The NintendoWare header only forward-declares the type, so this game-tree header describes the
// font name table that the layout building code reads.

namespace nn::ui2d {

/// The set of resources a layout is built from.
struct BuildResSet {
    u8 _0[0x8];                       // 0x00
    const FontNameTable* mFontNames;  // 0x08
    u8 _10[0x8];                      // 0x10
};

}  // namespace nn::ui2d
