#pragma once

#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {

class LayoutEx;
class TextBoxEx;

/// Animates the letters of a text box one by one.
class LetterAnimControl : public ControlBase {
public:
    LetterAnimControl();

    void initialize(sead::Heap* heap, TextBoxEx* text_box, LayoutEx* layout);
    void setSpeed(f32 speed);

private:
    u8 _28[0x80 - 0x28];  // 0x28
};
KSYS_CHECK_SIZE_NX150(LetterAnimControl, 0x80);

}  // namespace eui
