#pragma once

#include "KingSystem/System/UI/euiTextBoxEx.h"

namespace eui {

class FontMgr;
class LayoutEx;
class ScalableFontMgr;

/// A text box whose glyphs are registered on demand through the scalable font manager.
class ScalableFontTextBoxEx : public TextBoxEx {
public:
    ScalableFontTextBoxEx(const nn::ui2d::ResTextBox* res, const nn::ui2d::ResTextBox* res2,
                          const nn::ui2d::BuildArgSet& args,
                          nn::ui2d::TextBox::InitializeStringParam* param);
    ScalableFontTextBoxEx(const ScalableFontTextBoxEx& other, LayoutEx* layout);
    ~ScalableFontTextBoxEx() override;

    NN_RUNTIME_TYPEINFO(TextBoxEx)

    void Calculate(nn::ui2d::DrawInfo& draw_info, nn::ui2d::Pane::CalculateContext& context,
                   bool arg) override;
    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

    void reserveRegisterGlyphs_(ScalableFontMgr* mgr);
    s32 setStringNoPreproces(const char16_t* str, u16 length) override;
    s32 doPreprocess_(sead::BufferedSafeStringBase<char16_t>* out, u32* out_length, u32* line_count,
                      const char16_t* str, u32 length, s32 arg, bool flag, void* context) override;

private:
    enum class GlyphState : u32 {
        NeedsRegistration,
        WaitingForCache,
        Ready,
    };

    FontMgr* mFontMgr;                                       // 0x160
    GlyphState mGlyphState = GlyphState::NeedsRegistration;  // 0x168
    u32 mTextureCacheVersion = 0;                            // 0x16c
};
KSYS_CHECK_SIZE_NX150(ScalableFontTextBoxEx, 0x170);

}  // namespace eui
