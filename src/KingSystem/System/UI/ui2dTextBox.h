/**
 * @file TextBox.h
 * @brief Text box pane.
 */

#pragma once

#include <nn/ui2d/ui2d_TextBox.h>
#include "KingSystem/System/UI/nnFontWordWrapCallback.h"
#include "KingSystem/System/UI/ui2dRect.h"

namespace nn::ui2d {

/// Callback used by the font word wrapping to find where a line has to be broken.
class TextBox::WordWrapCallback : public nn::font::WordWrapCallback {
public:
    const uint16_t* GetLineBreakLimit(const uint16_t* str, const uint16_t* str_end) override = 0;
};

}  // namespace nn::ui2d
