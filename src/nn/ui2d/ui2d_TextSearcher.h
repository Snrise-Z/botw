#pragma once

#include <basis/seadTypes.h>

namespace nn::font {
template <typename T>
class TagProcessorBase;
}  // namespace nn::font

namespace nn::ui2d {

class Layout;
class TextBox;

/// Searches a layout for the text that a text box should display.
class TextSearcher {
public:
    /// The description of the text that a text box should display.
    struct TextInfo {
        const char16_t* text;  // 0x00
        u16 textLength;        // 0x08
        u16 _0a;               // 0x0a
        u32 bufferLength;      // 0x0c
        s32 lineCount;         // 0x10
    };

    struct TextInfoUtf8;

    virtual ~TextSearcher();

    virtual void SearchText(TextInfo* info, const char* name, Layout* layout, TextBox* text_box,
                            Layout* other);
    virtual void SearchTextUtf8(TextInfoUtf8* info, const char* name, Layout* layout,
                                TextBox* text_box, Layout* other);

    u64 _08;                                              // 0x08
    nn::font::TagProcessorBase<char16_t>* mTagProcessor;  // 0x10
};

}  // namespace nn::ui2d
