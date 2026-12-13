#pragma once

#include <basis/seadTypes.h>

// Declaration for the (not yet decompiled) nn::ui2d animation transform class. Only the members
// and functions that the decompiled code needs are declared.

namespace nn::ui2d {

class AnimTransform {
public:
    /// @return the animation's frame size.
    u16 GetFrameSize() const;

    u8 _0[0x20];
    f32 mFrame;  // 0x20
    u8 _24[0x57 - 0x24];
    u8 mEnabled;  // 0x57
};

}  // namespace nn::ui2d
