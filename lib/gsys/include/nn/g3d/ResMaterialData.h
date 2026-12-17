#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/detail/gfx_Sampler-api.nvn.8.h>
#include <nn/gfx/detail/gfx_Texture-api.nvn.8.h>
#include <nn/gfx/gfx_SamplerInfo.h>
#include <nn/util/util_BinTypes.h>

#include "KingSystem/Utils/Types.h"
#include "nn/g3d/ResMaterialShaderKey.h"

namespace nn::g3d {

/// Partial model of a g3d material resource's data block. The block is 0xb8 bytes; the material
/// object stores a back reference to its gsys extension at 0x88. Only the texture slot tables and
/// the extension pointer are declared, the remaining fields are unnamed.
struct ResMaterialData {
    u8 _00[0x28];
    /// The shading model and static shader option the material selects.
    ResMaterialShaderKey* mShaderKey;  // 0x28
    /// The texture views of the material's texture slots.
    const nn::gfx::detail::TextureViewImpl<nn::gfx::ApiVariationNvn8>** mTextureViewArray;  // 0x30
    /// The length-prefixed names of the material's texture slots.
    nn::util::BinString** mTextureNameArray;  // 0x38
    /// The samplers of the material's texture slots.
    nn::gfx::detail::SamplerImpl<nn::gfx::ApiVariationNvn8>* mSamplerArray;  // 0x40
    /// The sampler descriptors the samplers of the texture slots are built from.
    nn::gfx::SamplerInfo* mSamplerInfoArray;  // 0x48
    u8 _50[0x38];
    void* mEx;  // 0x88: the gsys extension attached to this material
    /// The NVN sampler ids registered for the material's texture slots.
    u64* mSamplerIdArray;  // 0x90
    /// The descriptor slots of the bound textures.
    u64* mDescriptorArray;  // 0x98
    u8 _a0[0x8];
    /// The number of sampler descriptors of the material.
    u8 mSamplerCount;  // 0xa8
    /// The number of texture slots.
    u8 mTextureCount;  // 0xa9
    u8 _aa[0xe];
};
KSYS_CHECK_SIZE_NX150(ResMaterialData, 0xb8);

}  // namespace nn::g3d
