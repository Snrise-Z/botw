#pragma once

#include <basis/seadTypes.h>

namespace nn::font {

/// Callback used by the word wrapping algorithm to find line break positions.
class WordWrapCallback {
public:
    virtual const u16* GetLineBreakLimit(const u16* begin, const u16* end) = 0;
};

}  // namespace nn::font
