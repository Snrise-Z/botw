#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_GpuAddress.h>

#include "KingSystem/Utils/Types.h"

#include <nn/vfx/vfx_Types.h>

namespace agl {
class DrawContext;
class TextureSampler;
}  // namespace agl

namespace nn::vfx {
class System;

// LIBRARY GAP: the VFX headers forward declare every custom shader enum except the texture type.
enum CustomShaderTextureType : int;

namespace detail {
class Shader;
}  // namespace detail
}  // namespace nn::vfx

namespace gsys {

/// Helpers for the custom shaders of the VFX library.
class CSUtil {
public:
    /// A temporary buffer that a custom shader constant buffer is written to.
    struct CustomShaderUbo {
        /// The CPU address the buffer is mapped at.
        /* 0x00 */ void* mHostAddress;
        /// The GPU address of the buffer.
        /* 0x08 */ nn::gfx::GpuAddress mGpuAddress;
    };
    KSYS_CHECK_SIZE_NX150(CustomShaderUbo, 0x18);

    /// Allocates a temporary buffer of \a size bytes from the system and stores its addresses in
    /// \a ubo. Returns whether the allocation succeeded.
    static bool GetUboTempBuffer(nn::vfx::System* system, CustomShaderUbo* ubo, u32 size);

    /// Binds \a ubo as the custom shader constant buffer with the given index.
    static void BindCustomShaderUbo(agl::DrawContext* draw_context, nn::vfx::detail::Shader* shader,
                                    CustomShaderUbo* ubo,
                                    nn::vfx::CustomShaderConstantBufferIndex index, u32 size);

    /// Binds \a sampler to the custom shader texture slots of the given texture type of the shader
    /// the core currently draws with. Does nothing while no sampler is given or no custom shader
    /// is bound on the core.
    static void BindCustomShaderTexture(agl::DrawContext* draw_context, nn::vfx::System* system,
                                        nn::vfx::CustomShaderTextureType type,
                                        const agl::TextureSampler* sampler);

    /// Stores \a host_address and \a size as the common custom shader constant buffer with the
    /// given index.
    static void SetCommonCustomShaderConstantBuffer(nn::vfx::System* system,
                                                    nn::vfx::CustomShaderConstantBufferIndex index,
                                                    void* host_address, unsigned long size);
};

}  // namespace gsys
