/**
 * @file TextBox.h
 * @brief Text box pane.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_TextSearcher.h>
#include <nn/ui2d/ui2d_Types.h>
#include <nn/util.h>
#include "KingSystem/System/UI/nnFontWordWrapCallback.h"
#include "KingSystem/System/UI/ui2dRect.h"
#include "KingSystem/Utils/Types.h"

namespace nn::font {
class FontBase;
template <typename T>
class TagProcessorBase;
template <typename T>
class TextWriterBase;
}  // namespace nn::font

namespace eui {
class LayoutEx;
}

namespace nn::ui2d {

class BuildResultInformation;
class Layout;
class ResTextBox;
class TextBox;
struct BuildArgSet;

/// A pane that draws a string of text.
class TextBox : public Pane {
public:
    /// The parameters used to initialize the string of a text box.
    struct InitializeStringParam {
        u8 flags;              // 0x00
        u8 _01[7];             // 0x01
        const char16_t* text;  // 0x08
        u8 _10[8];             // 0x10
        s64 length;            // 0x18
        s32 capacity;          // 0x20
    };

    /// Callback used by the font word wrapping to find where a line has to be broken.
    class WordWrapCallback : public nn::font::WordWrapCallback {
    public:
        const u16* GetLineBreakLimit(const u16* str, const u16* str_end) override = 0;
    };

    NN_RUNTIME_TYPEINFO(Pane)

    TextBox(BuildResultInformation* result_info, nn::gfx::Device* device,
            InitializeStringParam* param, const ResTextBox* res, const ResTextBox* res2,
            const BuildArgSet& args);
    TextBox(const TextBox& other, nn::gfx::Device* device);
    ~TextBox() override;

    void Finalize(nn::gfx::Device* device) override;
    s32 GetVertexColor(s32 index) override;
    void SetVertexColor(s32 index, const util::Unorm8x4& color) override;
    u8 GetVertexColorElement(s32 index) override;
    void SetVertexColorElement(u32 index, u8 value) override;
    u32 GetMaterialCount() const override;
    Material* GetMaterial(s32 index) const override;

    void Calculate(DrawInfo& draw_info, CalculateContext& context, bool arg) override;
    void DrawSelf(DrawInfo& draw_info, gfx::CommandBuffer& command_buffer) override;
    void LoadMtx(DrawInfo& draw_info) override;

    virtual void InitializeString(BuildResultInformation* result_info, nn::gfx::Device* device,
                                  const BuildArgSet& args, const InitializeStringParam& param);
    virtual void AllocateStringBuffer(nn::gfx::Device* device, u16 length);
    virtual void AllocateStringBuffer(nn::gfx::Device* device, u16 length, u16 capacity);
    virtual void FreeStringBuffer(nn::gfx::Device* device);
    virtual s32 SetString(const u16* text, u16 length);
    virtual bool SetStringUtf8(const char* text, u16 length);
    virtual s32 SetString(const u16* text, u16 length, u16 capacity);
    virtual bool SetStringUtf8(const char* text, u16 length, u16 capacity);
    virtual void SetupTextWriter(nn::font::TextWriterBase<u16>* writer);
    virtual void SetupTextWriterUtf8(nn::font::TextWriterBase<char>* writer);
    virtual bool InitializeStringWithTextSearcherInfo(nn::gfx::Device* device,
                                                      const BuildArgSet& args,
                                                      const TextSearcher::TextInfo& info);
    virtual bool InitializeStringWithTextSearcherInfoUtf8(nn::gfx::Device* device,
                                                          const BuildArgSet& args,
                                                          const TextSearcher::TextInfoUtf8& info);

    nn::font::FontBase* GetFont() const;
    s32 GetStringBufferLength() const;
    /// The string currently set on the text box.
    const char16_t* GetString() const { return mString; }
    u16 GetStringLength() const { return mStringLength; }
    f32 GetCharSpacing() const { return mCharSpacing; }
    void SetFontSize(const Size& size);

    /// @return the rectangle the text is currently drawn in, relative to the pane.
    Rect GetTextDrawRect() const;

protected:
    const char16_t* mString;                         // 0xe0
    const void* mResTextInfo;                        // 0xe8
    u32 _f0;                                         // 0xf0
    u32 _f4;                                         // 0xf4
    nn::font::FontBase* mFont;                       // 0xf8
    Size mFontSize;                                  // 0x100
    f32 mLineSpacing;                                // 0x108
    f32 mCharSpacing;                                // 0x10c
    nn::font::TagProcessorBase<u16>* mTagProcessor;  // 0x110
    u16 mStringBufferLength;                         // 0x118
    u16 mStringLength;                               // 0x11a
    u8 mTextFlags;                                   // 0x11c
    u8 _11d;                                         // 0x11d
    u8 _11e;                                         // 0x11e
    u8 _11f;                                         // 0x11f
    u32 _120;                                        // 0x120
    u32 _124;                                        // 0x124
    u32 _128;                                        // 0x128
    u32 _12c;                                        // 0x12c
    u32 _130;                                        // 0x130
    u32 _134;                                        // 0x134
    u32 _138;                                        // 0x138
    u32 _13c;                                        // 0x13c
    void* _140;                                      // 0x140
    Material* mMaterial;                             // 0x148
    void* _150;                                      // 0x150
    void* _158;                                      // 0x158
};
KSYS_CHECK_SIZE_NX150(TextBox, 0x160);

}  // namespace nn::ui2d
