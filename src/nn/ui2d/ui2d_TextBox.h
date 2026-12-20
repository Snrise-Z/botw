#pragma once

#include <nn/font/font_Util.h>

#include "nn/ui2d/ui2d_Pane.h"

namespace nn::ui2d {

/// A pane that renders a formatted text string.
class TextBox : public Pane {
public:
    NN_RUNTIME_TYPEINFO(Pane)

    TextBox();
    ~TextBox() override;

    /// Callback used by the text writer to find where a line has to be broken.
    class WordWrapCallback {
    public:
        virtual const u16* GetLineBreakLimit(const u16* str, const u16* str_end) = 0;
    };
};

}  // namespace nn::ui2d
