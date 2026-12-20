#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

class Layout;
class TextBox;

/// Looks a message up by name and fills the information a UI text box needs to display it.
class TextSearcher {
public:
    struct TextInfo {
        const char16_t* mString;  // 0x00
        s32 mLength;              // 0x08
        s32 mPage;                // 0x0c
        s32 mMessageIndex;        // 0x10
    };

    struct TextInfoUtf8 {
        const char* mString;  // 0x00
        s32 mLength;          // 0x08
        s32 mPage;            // 0x0c
        s32 mMessageIndex;    // 0x10
    };

    virtual ~TextSearcher() = default;

    virtual void SearchText(TextInfo* info, const char* name, Layout* layout, TextBox* text_box,
                            Layout* layout2);
    virtual void SearchTextUtf8(TextInfoUtf8* info, const char* name, Layout* layout,
                                TextBox* text_box, Layout* layout2);
};

}  // namespace nn::ui2d
