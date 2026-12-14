#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The parameter display (category, heart mark and number) of an item slot.
class ItemParamPart {
public:
    ItemParamPart();
    virtual ~ItemParamPart();

    void init(eui::LayoutEx* layout);
    void setValue(s32 value, s32 number, s32 mode);
    void setNumberText(s32 number);

private:
    eui::LayoutEx* mLayout = nullptr;            // 0x08
    eui::Animator* mCategoryAnim = nullptr;      // 0x10
    eui::Animator* mHeartMarkOffAnim = nullptr;  // 0x18
    eui::Animator* mNumberAnim = nullptr;        // 0x20
};
KSYS_CHECK_SIZE_NX150(ItemParamPart, 0x28);

}  // namespace uking::ui
