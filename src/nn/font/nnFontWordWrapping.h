#pragma once

#include <basis/seadTypes.h>
#include <nn/font/nnFontWordWrapCallback.h>
#include <nn/font/nnFontWordWrapConfig.h>

namespace nn::font {

/// Wraps a string of text onto multiple lines.
class WordWrapping {
public:
    static void CalculateWordWrapping(u32* outLength, u16* out, u32 outCapacity, const u16* text,
                                      u32 textLength, WordWrapCallback& callback,
                                      const WordWrapConfig& config);
};

}  // namespace nn::font
