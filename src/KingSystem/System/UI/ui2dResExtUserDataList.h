#pragma once

#include <nn/ui2d/ui2d_ResExtUserData.h>

namespace nn::ui2d {

/// A list of extra user data entries attached to a pane. The entries are stored inline, one after
/// the other, and each entry's name is stored at the offset the entry carries. The NintendoWare
/// header only forward-declares the type, so this game-tree header defines the layout the
/// decompiled layout code walks.
struct ResExtUserDataList {
    uint8_t _00[8];           // 0x00
    uint16_t mCount;          // 0x08
    uint8_t _0a[2];           // 0x0a
    ResExtUserData mData[1];  // 0x0c
};

}  // namespace nn::ui2d
