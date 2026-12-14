#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/detail/gfx_Texture-api.nvn.8.h>
#include <nn/util/util_BinTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// Partial model of a g3d material animation resource's data block. Only the fields used by gsys
/// and the agl g3d helpers are declared; the name is stored as a two-byte-length-prefixed string.
struct ResMaterialAnimData {
    u8 _0[0x10];
    nn::util::BinPtrToString mName;  // 0x10
    u8 _18[0x20];
    /// The texture views of the animation's texture slots.
    const nn::gfx::detail::TextureViewImpl<nn::gfx::ApiVariationNvn8>** mTextureViewArray;  // 0x38
    /// The length-prefixed names of the animation's texture slots.
    nn::util::BinString** mTextureNameArray;  // 0x40
    u8 _48[0x10];
    /// The descriptor slots of the bound textures.
    u64* mDescriptorArray;  // 0x58
    u8 _60[0x16];
    /// The number of texture slots.
    u16 mTextureCount;  // 0x76
};
KSYS_CHECK_SIZE_NX150(ResMaterialAnimData, 0x78);

}  // namespace nn::g3d
