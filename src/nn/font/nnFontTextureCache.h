#pragma once

#include <basis/seadTypes.h>
#include <nn/font/nnFontFontBase.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include <nn/gfx/gfx_Texture.h>
#include <nn/gfx/gfx_Types.h>

namespace sead {
class Heap;
}

namespace nn::font {

/// Caches the glyph textures of the scalable fonts.
class TextureCache {
public:
    /// Arguments describing how the texture cache's memory should be set up.
    struct InitializeArg {
        u32 mGlyphCount;                              // 0x00
        u32 _04;                                      // 0x04
        void* (*mAllocateFunction)(u64, u64, void*);  // 0x08
        sead::Heap* mHeap;                            // 0x10
        u8 _18[0x4dd0 - 0x18];                        // 0x18
    };

    TextureCache();
    virtual ~TextureCache();

    void Initialize(nn::gfx::Device* device, const InitializeArg& arg, nn::gfx::MemoryPool* pool,
                    s64 size, u64 offset);
    void RegisterTextureViewToDescriptorPool(
        bool (*callback)(nn::gfx::DescriptorSlot*,
                         const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>&, void*),
        void* user_data);

    void CompleteTextureCache();
    void ResetTextureCache();
    void UpdateTextureCache();

private:
    u8 _08[0x1bb8 - 0x08];  // 0x08
};

}  // namespace nn::font
