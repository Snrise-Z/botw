#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// Displays a numeric parameter (e.g. an item's attack power) with its category and colour.
class NumberPart {
public:
    NumberPart();
    virtual ~NumberPart();

    void initAnimators(eui::LayoutEx* layout);
    void setValue(u32 value, s32 number, s32 mode);
    void setText(s32 number, bool mode);
    void setCompareValues(u32 value, s32 old_number, s32 new_number, s32 old_mode, s32 new_mode);

private:
    eui::LayoutEx* mLayout = nullptr;          // 0x08
    eui::Animator* mTexPatternAnim = nullptr;  // 0x10
    eui::Animator* mColorAnim = nullptr;       // 0x18
    eui::Animator* mNumberAnim = nullptr;      // 0x20
    eui::Animator* mNumberOldAnim = nullptr;   // 0x28
};
KSYS_CHECK_SIZE_NX150(NumberPart, 0x30);

}  // namespace uking::ui
