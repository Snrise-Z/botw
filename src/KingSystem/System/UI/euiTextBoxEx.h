#pragma once

#include <basis/seadTypes.h>

#include "nn/font/nnFontTextWriterBase.h"
#include "nn/ui2d/ui2d_TextBox.h"

namespace eui {

/// Text box with word wrapping support.
class TextBoxEx : public nn::ui2d::TextBox {
public:
    ~TextBoxEx() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::TextBox)

    class WordWrapCallback : public nn::ui2d::TextBox::WordWrapCallback {
    public:
        const u16* GetLineBreakLimit(const u16* str, const u16* str_end) override;

    private:
        nn::font::TextWriterBase<u16>* mWriter;  // 0x08
    };
};

}  // namespace eui
