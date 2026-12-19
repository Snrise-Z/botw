#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_Buffer.h>
#include <nn/gfx/gfx_BufferInfo.h>
#include <nn/gfx/gfx_Enum.h>

#include "KingSystem/Utils/Types.h"

namespace nn::util {
class ResDic;
}

namespace nn::g3d {

/// Partial model of a g3d vertex resource. Only the members the decompiled code reads are named.
class ResVertex {
public:
    /// One vertex attribute declared by the vertex resource.
    struct Attribute {
        u8 _00[0x8];                       // 0x00
        nn::gfx::AttributeFormat mFormat;  // 0x08
        u16 mOffset;                       // 0x0c
        u8 mBufferIndex;                   // 0x0e
    };
    KSYS_CHECK_SIZE_NX150(Attribute, 0x10);

    /// One vertex buffer of the vertex resource.
    struct VertexBuffer {
        u32 mStride;  // 0x00
        u8 _04[0xc];  // 0x04
    };
    KSYS_CHECK_SIZE_NX150(VertexBuffer, 0x10);

    /* 0x00 */ u8 _00[0x10];
    /// The vertex attributes of the vertex resource.
    /* 0x10 */ const Attribute* mAttributes;
    /// The names of the vertex attributes.
    /* 0x18 */ nn::util::ResDic* mAttributeDic;
    /* 0x20 */ u8 _20[0x10];
    /// The graphics buffers the vertex resource was set up with.
    /* 0x30 */ nn::gfx::detail::BufferImpl<nn::gfx::DefaultApi>* const* mBuffers;
    /// The buffer descriptions the graphics buffers are created from.
    /* 0x38 */ nn::gfx::BufferInfo* mBufferInfos;
    /// The vertex buffers of the vertex resource.
    /* 0x40 */ const VertexBuffer* mVertexBuffers;
    /* 0x48 */ u8 _48[0x10];
    /// The number of vertices in the vertex resource.
    /* 0x58 */ s32 mVertexCount;
};

}  // namespace nn::g3d
