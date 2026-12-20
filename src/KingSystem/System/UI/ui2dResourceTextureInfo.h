#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_Enum.h>
#include <nn/gfx/gfx_Texture.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the nn::ui2d resource texture info type used by the UI code. It holds the GPU
// texture that a ui2d resource loaded and the descriptor slot its texture view is registered
// with. Only the members and the virtual functions the decompiled code uses are modelled; the
// other lookups are declared in the original's vtable order so that the slots match.

namespace nn::ui2d {

class ResourceTextureInfo {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    // nn::gfx::DescriptorSlot's constructor is declared out of line in the SDK headers while the
    // original inlines it into the invalid-value store, so the slot is stored as its data.
    ResourceTextureInfo() : mTextureSlot{static_cast<u64>(-1)} {}
    virtual ~ResourceTextureInfo() = default;

    /// Releases the GPU texture and the texture view the info holds.
    virtual void Finalize(gfx::Device* device);
    /// @return the dimensions of the texture, which the original returns as two 16-bit values.
    virtual u32 GetSize() const;
    /// @return the image format of the texture.
    virtual gfx::ImageFormat GetFormat() const;
    /// @return whether the info holds a usable texture.
    virtual bool IsValid() const;
    virtual const gfx::TTextureView<gfx::ApiVariationNvn8>& GetTextureView() const;
    virtual gfx::TTextureView<gfx::ApiVariationNvn8>& GetTextureView();

    gfx::DescriptorSlotData mTextureSlot;  // 0x08
    void* mTexture;                        // 0x10
};
KSYS_CHECK_SIZE_NX150(ResourceTextureInfo, 0x18);

}  // namespace nn::ui2d
