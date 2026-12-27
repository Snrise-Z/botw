#include "KingSystem/System/UI/euiScalableFontTextBoxEx.h"

namespace eui {

s32 ScalableFontTextBoxEx::setStringNoPreproces(const char16_t* str, u16 length) {
    const s32 result = TextBoxEx::setStringNoPreproces(str, length);
    mGlyphState = GlyphState::NeedsRegistration;
    return result;
}

void ScalableFontTextBoxEx::DrawSelf(nn::ui2d::DrawInfo& draw_info,
                                     nn::gfx::CommandBuffer& command_buffer) {
    if (mGlyphState == GlyphState::Ready)
        nn::ui2d::TextBox::DrawSelf(draw_info, command_buffer);
}

s32 ScalableFontTextBoxEx::doPreprocess_(sead::BufferedSafeStringBase<char16_t>* out,
                                         u32* out_length, u32* line_count, const char16_t* str,
                                         u32 length, s32 arg, bool flag, void* context) {
    const s32 result =
        TextBoxEx::doPreprocess_(out, out_length, line_count, str, length, arg, flag, context);
    mGlyphState = GlyphState::NeedsRegistration;
    return result;
}

}  // namespace eui
