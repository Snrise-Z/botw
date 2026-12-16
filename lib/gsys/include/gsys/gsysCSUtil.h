#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_GpuAddress.h>

#include "KingSystem/Utils/Types.h"

namespace nn::vfx {
class System;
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
};

}  // namespace gsys
