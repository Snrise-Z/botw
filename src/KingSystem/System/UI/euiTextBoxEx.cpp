#include "KingSystem/System/UI/euiTextBoxEx.h"

#include "nn/ui2d/ui2d_DynamicCast.h"

namespace eui {

const u16* TextBoxEx::WordWrapCallback::GetLineBreakLimit(const u16* str, const u16* str_end) {
    return mWriter->FindPosOfWidthLimit(str, static_cast<s32>(str_end - str));
}

}  // namespace eui

template eui::TextBoxEx* nn::ui2d::DynamicCast<eui::TextBoxEx*, nn::ui2d::Pane>(nn::ui2d::Pane*);
