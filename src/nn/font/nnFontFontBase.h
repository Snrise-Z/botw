#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>

// The nnware font headers in this repository only declare nn::font::detail::RuntimeTypeInfo; the
// font base class used by the decompiled eui UI code is modelled here.

namespace nn::font {

/// Base class of the fonts managed by eui::FontMgr.
class FontBase {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    FontBase() = default;
    virtual ~FontBase() = default;

    virtual s32 GetFontType() const;
    virtual s32 GetFontWidth() const;
    virtual s32 GetFontHeight() const;
};

}  // namespace nn::font
