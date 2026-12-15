#pragma once

#include "KingSystem/System/UI/euiTextBoxEx.h"

namespace nn::ui2d {
class DrawInfo;
class ResTextBox;
struct BuildArgSet;
}  // namespace nn::ui2d

namespace eui {

class LayoutEx;
class ScalableFontMgr;

/// A text box that draws its glyphs with a scalable font.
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
    void reserveRegisterGlyphs_(ScalableFontMgr* mgr);
    s32 setStringNoPreproces(const char16_t* str, u16 length) override;
    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;
    s32 doPreprocess_(sead::BufferedSafeStringBase<char16_t>* out, u32* out_length, u32* line_count,
                      const char16_t* str, u32 length, s32 arg, bool flag, void* context) override;

    u8 _160[0x10];  // 0x160
};
KSYS_CHECK_SIZE_NX150(ScalableFontTextBoxEx, 0x170);

}  // namespace eui
