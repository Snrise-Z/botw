#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/euiControlBase.h"

namespace eui {

/// Control that reveals its text one character at a time.
class LetterAnimControl : public ControlBase {
public:
    void flush();
    void changeText(const char16_t* text, u16 start, u32 count);
};

}  // namespace eui
