#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_Types.h>
#include <nvn/nvn.h>
#include "KingSystem/Utils/Types.h"
#include "common/aglGPUCommon.hpp"
#include "common/aglGPUMemAddr.h"
#include "g3d/aglVertexFormatInfo.h"

namespace agl {

class VertexBuffer {
public:
    VertexBuffer();
    virtual ~VertexBuffer();

    // Prepares the NVN buffer that backs the vertex data. stride is the number of bytes of one
    // vertex, size the number of bytes of vertex data.
    void setUpBuffer(ConstGPUMemVoidAddr addr, u64 stride, u64 size);

    // Declares one vertex stream: the format and offset of the attribute it feeds and whether it
    // is instanced.
    void setUpStream(s32 streamIdx, VertexStreamFormat format, u64 offset, bool instanced);

    // Points the vertex buffer at an already existing NVN buffer.
    void setBufferPtr(ConstGPUMemVoidAddr addr, u32 size);

    void flushCPUCache(u32 offset, u64 size) const;

    const GPUMemAddrBase& getMemAddr() const { return mMemAddr; }
    u32 getSize() const { return mSize; }

private:
    static const s32 cStreamNum = 16;

    // One entry of the vertex attribute state built from the streams of this buffer.
    struct VertexStream {
        VertexStreamFormat mFormat = VertexStreamFormat::cVertexStreamFormat_R8_uNorm;  // 0x0
        u32 mOffset = 0;                                                                // 0x4
        bool mEnable = false;                                                           // 0x8
        bool mInstanced = false;                                                        // 0x9
    };
    static_assert(sizeof(VertexStream) == 0xc);

    NVNbuffer mBufferObj;               // 0x08
    VertexStream mStreams[cStreamNum];  // 0x38
    GPUMemAddrBase mMemAddr;            // 0xf8
    u32 mStride;                        // 0x110
    u32 mVertexNum;                     // 0x114
    u32 mSize;                          // 0x118
    u8 _11c[0x120 - 0x11c];             // 0x11c
};
KSYS_CHECK_SIZE_NX150(VertexBuffer, 0x120);

}  // namespace agl
