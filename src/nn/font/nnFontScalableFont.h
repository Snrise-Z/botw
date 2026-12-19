#pragma once

#include <basis/seadTypes.h>
#include <nn/font/nnFontFont.h>

namespace nn::font {

class TextureCache;

/// A font that can be rasterised at runtime by a TextureCache.
class ScalableFont : public Font {
public:
    NN_RUNTIME_TYPEINFO(Font)

    struct InitializeArg {
        nn::font::TextureCache* mTextureCache;  // 0x00
        u32 mSize;                              // 0x08
        u16 mIndex;                             // 0x0c
        u8 mBorderEffect;                       // 0x0e
        u8 mStyle;                              // 0x0f
        u32 mFlags;                             // 0x10

        void SetDefault();
    };

    ScalableFont();
    ~ScalableFont() override;

    void Initialize(const InitializeArg& arg);

    /// Re-registers the glyphs of the alternate character set.
    void RegisterAlternateCharGlyph() const;

private:
    u8 _10[0x38 - 0x10];  // 0x10
};

}  // namespace nn::font
