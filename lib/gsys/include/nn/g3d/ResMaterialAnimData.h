#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/detail/gfx_Texture-api.nvn.8.h>
#include <nn/util/util_BinTypes.h>

#include "KingSystem/Utils/Types.h"
#include "nn/g3d/ResPerMaterialAnim.h"

namespace nn::g3d {

/// Partial model of a g3d material animation resource's data block. Only the fields used by gsys
/// and the agl g3d helpers are declared; the name is stored as a two-byte-length-prefixed string.
struct ResMaterialAnimData {
    u8 _0[0x10];
    nn::util::BinPtrToString mName;  // 0x10
    u8 _18[0x18];                    // 0x18
    /// The per-material animations of the resource.
    ResPerMaterialAnim* mPerMaterialAnims;  // 0x30
    /// The texture views of the animation's texture slots.
    const nn::gfx::detail::TextureViewImpl<nn::gfx::ApiVariationNvn8>** mTextureViewArray;  // 0x38
    /// The length-prefixed names of the animation's texture slots.
    nn::util::BinString** mTextureNameArray;  // 0x40
    u8 _48[0x10];
    /// The descriptor slots of the bound textures.
    u64* mDescriptorArray;  // 0x58
    u8 mFlags;              // 0x60
    u8 _61[0x3];            // 0x61
    u16 mMaterialCount;     // 0x64
    u16 mFrameCount;        // 0x66
    u8 _68[0x8];            // 0x68
    u16 mShapeCount;        // 0x70
    u16 mNodeCount;         // 0x72
    u8 _74[0x2];            // 0x74
    /// The number of texture slots.
    u16 mTextureCount;  // 0x76
};
KSYS_CHECK_SIZE_NX150(ResMaterialAnimData, 0x78);

}  // namespace nn::g3d
