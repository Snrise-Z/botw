#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include "KingSystem/System/UI/nnFontTagProcessorBase.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadMessageSetBase.h"

namespace nn::font {
class FontBase;
}

namespace eui {

class MessageMgr;
class FontMgr;

/// Rewrites the tags embedded in the localized messages and applies them to the text writer when
/// the text is printed or measured.
class TagProcessor : public nn::font::TagProcessorBase<unsigned short> {
public:
    using PrintContext = nn::font::PrintContext<unsigned short>;
    /// A tag as it is stored in a message string: a header (escape, group code, type and payload
    /// size in bytes) followed by the payload.
    using TagInfo = sead::MessageSet<char16_t>::TagInfo;

    NN_RUNTIME_TYPEINFO(nn::font::TagProcessorBase<unsigned short>)

    TagProcessor(MessageMgr* msgMgr, FontMgr* fontMgr);
    ~TagProcessor() override = default;

    FontMgr* getFontMgr() const { return mFontMgr; }

    void Process(u32 code, PrintContext* context) override;
    void CalculateRect(nn::font::Rectangle* rect, PrintContext* context, u32 code) override;
    void BeginPrint(PrintContext* context) override;
    void EndPrint(PrintContext* context) override;
    void BeginCalculateRect(PrintContext* context) override;
    void EndCalculateRect(PrintContext* context) override;
    s32 Preprocess(unsigned short* out, u32* out_length, u32* line_count, u32 out_capacity,
                   const unsigned short* str, u32 length, s32 arg, s32 max_line_count, bool flag,
                   void* context) override;

    /// Writes an alpha tag (an eui tag) to out and returns the position after it.
    static char16_t* setAlphaTag(char16_t* out, bool flag, u8 alpha);
    /// Writes a skip tag (an eui tag) to out and returns the position after it.
    static char16_t* setSkipTag(char16_t* out, u16 count);
    /// Writes a fit width tag (an eui tag) to out and returns the position after it.
    static char16_t* setFitWidthTag(char16_t* out, u16 width, f32 value);
    /// Writes a size tag (a system tag) to out and returns the position after it.
    static char16_t* setSizeTag(char16_t* out, u16 size);

protected:
    /// System tags (group 0). The text a ruby tag replaces is only copied when ruby text is on.
    virtual void preProcessSystemTag_(const TagInfo* info, char16_t* out, u32* out_length,
                                      u32* line_count, u32 capacity, const char16_t* str,
                                      u32 length, void* context);
    /// Eui tags (group 1).
    virtual void preProcessEuiTag_(const TagInfo* info, char16_t* out, u32* out_length,
                                   u32* line_count, u32 capacity, const char16_t* str, u32 length,
                                   void* context);
    /// Eui pict font tags, which are expanded into the tags that are printed.
    virtual void preProcessEuiPictFontTag_(const TagInfo* info, char16_t* out, u32* out_length,
                                           u32* line_count, u32 capacity, const char16_t* str,
                                           u32 length, void* context);
    /// Grammar tags (group 0xc9).
    virtual void preProcessGrammarTag_(const TagInfo* info, char16_t* out, u32* out_length,
                                       u32* line_count, u32 capacity, const char16_t* str,
                                       u32 length, void* context);
    /// Application tags (every other group).
    virtual void preProcessAppTag_(const TagInfo* info, char16_t* out, u32* out_length,
                                   u32* line_count, u32 capacity, const char16_t* str, u32 length,
                                   void* context);

    /// Applies the tag while printing (rect is null) or measuring (rect is not null).
    /// Returns true when the text is to continue on a new page.
    virtual bool process_(u16 code, PrintContext* context, nn::font::Rectangle* rect);
    /// Eui tags (group 1).
    virtual bool processEuiTag_(const TagInfo* info, PrintContext* context,
                                nn::font::Rectangle* rect, const char16_t* str);
    /// Application tags (every other group).
    virtual bool processAppTag_(const TagInfo* info, PrintContext* context,
                                nn::font::Rectangle* rect, const char16_t* str);
    /// A system tag that puts ruby text above the following base text.
    virtual s32 processRubyTag_(const TagInfo* info, PrintContext* context,
                                nn::font::Rectangle* rect, const char16_t* str);
    /// A system tag that selects the font of the following text.
    virtual bool processFontTag_(const TagInfo* info, PrintContext* context,
                                 nn::font::Rectangle* rect, const char16_t* str);
    /// A system tag that scales the following text.
    virtual bool processSizeTag_(const TagInfo* info, PrintContext* context,
                                 nn::font::Rectangle* rect, const char16_t* str);
    /// A system tag that selects a gradation color.
    virtual bool processColorTag_(const TagInfo* info, PrintContext* context,
                                  nn::font::Rectangle* rect, const char16_t* str);
    /// A system tag that ends the current page.
    virtual bool processPageBreakTag_(const TagInfo* info, PrintContext* context,
                                      nn::font::Rectangle* rect, const char16_t* str);
    /// An eui tag that sets the alpha of the following text.
    virtual bool processAlphaTag_(const TagInfo* info, PrintContext* context,
                                  nn::font::Rectangle* rect, const char16_t* str);
    /// An eui tag that replaces the font of the following text by a picture font.
    virtual bool processPictFontProcessTag_(const TagInfo* info, PrintContext* context,
                                            nn::font::Rectangle* rect, const char16_t* str);
    /// An eui tag that skips the given number of characters.
    virtual bool processSkipTag_(const TagInfo* info, PrintContext* context,
                                 nn::font::Rectangle* rect, const char16_t* str);
    /// An eui tag that squeezes the following text into a given width.
    virtual bool processFitWidthTag_(const TagInfo* info, PrintContext* context,
                                     nn::font::Rectangle* rect, const char16_t* str);

    virtual f32 getRubyScale_() const;
    virtual f32 getRubyScaleMax_() const;
    virtual f32 getRubyBaseLinkOffset_() const;
    virtual f32 getRubyCharSpace_() const;
    virtual f32 getPictFontScale_() const;
    /// Looks up the picture font to use for the font index stored in a pict font tag.
    virtual void getPictFontCodeAndFont_(char16_t* code, u16* font, u8 index) const;

    /// The color pair the color and alpha tags work with.
    sead::Color4u8 mColor1 = sead::Color4u8(0, 0, 0, 0xff);  // 0x08
    sead::Color4u8 mColor2 = sead::Color4u8(0, 0, 0, 0xff);  // 0x0c
    /// The font a font tag falls back to when its font index is invalid.
    const nn::font::FontBase* mDefaultFont = nullptr;  // 0x10
    /// The font a pict font tag falls back to when its font index is invalid.
    const nn::font::FontBase* mPictFont = nullptr;  // 0x18
    /// The writer state a picture font tag saves and restores.
    f32 mSavedCharWidthScale = 0.0f;  // 0x20
    f32 mSavedScaleX = 0.0f;          // 0x24
    f32 mSavedScaleY = 0.0f;          // 0x28
    /// The scale of the context the text is currently printed in.
    f32 mScaleX = 1.0f;  // 0x2c
    f32 mScaleY = 1.0f;  // 0x30
    /// Nesting depth of the BeginPrint/BeginCalculateRect calls; the context state is only
    /// captured at the outermost level.
    u32 mDepth = 0;           // 0x34
    MessageMgr* mMessageMgr;  // 0x38
    FontMgr* mFontMgr;        // 0x40
    /// Whether the text a system tag replaces is copied, in addition to the ruby text option.
    u8 mCopySystemTagText = 1;  // 0x48
    /// The alpha set by the alpha tag.
    u8 mAlpha = 0xff;  // 0x49
    /// The alpha of mColor1 and mColor2 before the alpha tag is applied.
    u8 mColor1Alpha = 0xff;  // 0x4a
    u8 mColor2Alpha = 0xff;  // 0x4b
};

KSYS_CHECK_SIZE_NX150(TagProcessor, 0x50);

}  // namespace eui
