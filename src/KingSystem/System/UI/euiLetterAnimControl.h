#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {

class LayoutEx;
class TextBoxEx;

/// Control that reveals its text one character at a time.
class LetterAnimControl : public ControlBase {
public:
    LetterAnimControl();

    void initialize(sead::Heap* heap, TextBoxEx* text_box, LayoutEx* layout);
    void setSpeed(f32 speed);
    void flush();
    void changeText(const char16_t* text, u16 start, u32 count);

private:
    u8 _28[0x80 - 0x28];  // 0x28
};
KSYS_CHECK_SIZE_NX150(LetterAnimControl, 0x80);

}  // namespace eui
