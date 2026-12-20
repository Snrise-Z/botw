#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

/// A text box resource. The NintendoWare header only forward-declares the type, so this game-tree
/// header describes the font index the layout building code reads.
class ResTextBox {
public:
    u8 _0[0x5a];     // 0x00
    u16 mFontIndex;  // 0x5a
};

}  // namespace nn::ui2d
