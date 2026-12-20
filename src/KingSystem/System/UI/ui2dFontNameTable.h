#pragma once

#include <basis/seadTypes.h>

// Declaration for the (not yet decompiled) nn::ui2d font name table used by the UI code.
// The NintendoWare header only forward-declares the type, so this game-tree header describes the
// offsets the layout building code reads.

namespace nn::ui2d {

/// The names of the fonts that a build resource set can refer to. The names are stored after a
/// table of offsets into them, and each offset is relative to the start of that table.
class FontNameTable {
public:
    /// Returns the name of the font at the given index.
    const char* getName(u32 index) const {
        return reinterpret_cast<const char*>(mOffsets) + mOffsets[index];
    }

private:
    u8 _0[0xc];       // 0x00
    u32 mOffsets[1];  // 0x0c
};

}  // namespace nn::ui2d
