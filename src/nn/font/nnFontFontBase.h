#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_Device.h>

// The nnware font headers in this repository only declare nn::font::detail::RuntimeTypeInfo; the
// font base class used by the decompiled eui UI code is modelled here.

namespace nn::font {

struct CharWidths;

/// Base class of the fonts managed by eui::FontMgr.
class FontBase {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    FontBase() = default;
    virtual ~FontBase() = default;

    virtual void Finalize(nn::gfx::Device*);
    virtual s32 GetWidth() const;
    virtual s32 GetHeight() const;
    virtual s32 GetAscent() const;
    virtual s32 GetDescent() const;
    virtual s32 GetMaxCharWidth() const;
    virtual s32 GetType() const;
    virtual u32 GetTextureFormat() const;
    virtual s32 GetLineFeed() const;
    virtual const CharWidths& GetDefaultCharWidths() const;
    virtual void SetLineFeed(s32);
    virtual void SetDefaultCharWidths(const CharWidths&);
    virtual void SetAlternateChar(u32);
    /// Returns the advance width of the glyph the given character code maps to.
    virtual s32 GetCharWidth(u32) const;
};

}  // namespace nn::font
