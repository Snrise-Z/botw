#pragma once

#include <basis/seadTypes.h>
#include <common/aglGPUMemAddr.h>
#include <g3d/aglVertexFormatInfo.h>
#include "KingSystem/Utils/Types.h"

namespace agl {

class VertexBuffer {
public:
    VertexBuffer();
    virtual ~VertexBuffer();

    void setUpBuffer(ConstGPUMemVoidAddr addr, u64 size, u64 stride);
    void setUpStream(int stream, VertexStreamFormat format, u64 offset, bool normalized);

    const GPUMemAddrBase& getMemAddr() const { return mMemAddr; }
    u32 getSize() const { return mSize; }

private:
    u8 _08[0xf8 - 0x08];      // 0x08
    GPUMemAddrBase mMemAddr;  // 0xf8
    u32 mStride;              // 0x110
    u32 mVertexNum;           // 0x114
    u32 mSize;                // 0x118
    u8 _11c[0x120 - 0x11c];   // 0x11c
};
KSYS_CHECK_SIZE_NX150(VertexBuffer, 0x120);

}  // namespace agl
