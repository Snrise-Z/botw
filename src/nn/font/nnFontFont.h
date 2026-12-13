#pragma once

#include <basis/seadTypes.h>
#include <nn/font/nnFontFontBase.h>

// The nnware font headers only declare nn::font::detail::RuntimeTypeInfo, so the concrete font
// hierarchy used by the decompiled eui UI code is modelled here.

namespace nn::font {

/// Base class of the concrete fonts (resource fonts, scalable fonts).
class Font : public FontBase {
public:
    NN_RUNTIME_TYPEINFO(FontBase)

    Font();
    ~Font() override;

private:
    u16 _08;  // 0x08
};

}  // namespace nn::font
