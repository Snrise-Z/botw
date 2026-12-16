#pragma once

#include "KingSystem/System/UI/euiTextBoxEx.h"

namespace eui {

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
    s32 setStringNoPreproces(const char16_t* str, u16 length);

private:
    ScalableFontMgr* mFontMgr;  // 0x160
    u64 _168;                   // 0x168
};
KSYS_CHECK_SIZE_NX150(ScalableFontTextBoxEx, 0x170);

}  // namespace eui
