#pragma once

#include <basis/seadTypes.h>

#include <nn/gfx/detail/gfx_Buffer-api.nvn.8.h>
#include <nn/gfx/gfx_Common.h>

#include "KingSystem/Utils/Types.h"

namespace agl::g3d {

/// View of the vertex buffers that an agl::g3d::ModelShaderAttribute holds. The agl class keeps
/// the buffers private and only exposes their stride and size, so gsys maps them through this
/// view.
struct ModelShaderAttributeData {
    /// One vertex buffer bound to the shader.
    struct VertexBuffer {
        /// The buffer that holds the vertices.
        const nn::gfx::detail::BufferImpl<nn::gfx::DefaultApi>* mBuffer;  // 0x0
        u32 mStride;                                                      // 0x8
        u32 mSize;                                                        // 0xc
    };
    KSYS_CHECK_SIZE_NX150(VertexBuffer, 0x10);

    u8 _00[0x08];                     // 0x00
    VertexBuffer mVertexBuffers[16];  // 0x08
};
KSYS_CHECK_SIZE_NX150(ModelShaderAttributeData, 0x108);

}  // namespace agl::g3d
