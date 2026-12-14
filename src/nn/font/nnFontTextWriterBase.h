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

    /// @return the position in str at which a line would exceed the writer's width limit.
    const T* FindPosOfWidthLimit(const T* str, s32 length) const;
};

}  // namespace nn::font
