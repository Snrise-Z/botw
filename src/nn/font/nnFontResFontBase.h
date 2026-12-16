#pragma once

#include <nn/font/nnFontFontBase.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Texture.h>

namespace nn::font {

/// Base class of the fonts stored in a resource archive.
class ResFontBase : public FontBase {
public:
    /// Registers the font's texture views with the graphics device's descriptor pool.
    void RegisterTextureViewToDescriptorPool(
        bool (*callback)(nn::gfx::DescriptorSlot*,
                         const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>&, void*),
        void* user_data);
};

}  // namespace nn::font
