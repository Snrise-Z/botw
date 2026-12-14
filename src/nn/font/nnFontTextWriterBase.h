#pragma once

#include <basis/seadTypes.h>

namespace nn::font {

/// Base class of the font text writers. Only the functions used by the decompiled UI code are
/// declared here.
template <typename T>
class TextWriterBase {
public:
    TextWriterBase();
    ~TextWriterBase();

    f32 CalculateStringWidth(const T* str, s32 count) const;
    /// @return the position in str at which a line would exceed the writer's width limit.
    const T* FindPosOfWidthLimit(const T* str, s32 length) const;

    u8 _00[0x3c];     // 0x00
    f32 mWidthLimit;  // 0x3c
    u8 _40[0x30];     // 0x40
};

}  // namespace nn::font
