#pragma once

#include <basis/seadTypes.h>
#include <nn/font/nnFontResFontBase.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_MemoryPool.h>

namespace nn::font {

/// A font loaded from a resource archive.
class ResFont : public ResFontBase {
public:
    ResFont();
    ~ResFont() override;

    void SetResource(nn::gfx::Device* device, void* resource,
                     nn::gfx::TMemoryPool<nn::gfx::ApiVariationNvn8>* pool, s64 size, u64 offset);

private:
    /// The remainder of the resource font's internal state.
    u8 _08[0xa8 - sizeof(ResFontBase)];  // 0x08
};

}  // namespace nn::font
