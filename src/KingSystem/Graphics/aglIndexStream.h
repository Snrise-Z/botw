#pragma once

#include <basis/seadTypes.h>
#include <nvn/nvn.h>
#include <nvn/nvn_FuncPtrInline.h>
#include "KingSystem/Utils/Types.h"
#include "common/aglDrawContext.h"
#include "common/aglGPUMemAddr.h"

namespace agl {

// The values match the index types NVN uses when the stream is bound for a draw call.
enum IndexStreamFormat {
    cIndexStreamFormat_U8,
    cIndexStreamFormat_U16,
    cIndexStreamFormat_U32,
};

class IndexStream {
public:
    IndexStream();
    virtual ~IndexStream();

    /// Points the stream at the index data that the given GPU memory address holds.
    void setUpStream_(ConstGPUMemVoidAddr addr, IndexStreamFormat format, u32 numIndices);

    /// Flushes the CPU cache for the indices in the range [start, start + count).
    void flushCPUCache(u32 start, u32 count) const;

    /// Sets the primitive the indices are drawn with.
    void setDrawPrimitive(NVNdrawPrimitive primitive) { mDrawPrimitive = primitive; }

    /// Draws the indices as the stream's primitive; a stream without indices draws nothing.
    void draw(agl::DrawContext* draw_context) const {
        if (mNumIndices == 0)
            return;

        NVNcommandBuffer* command_buffer =
            draw_context->getCommandBuffer()->ToData()->pNvnCommandBuffer;
        nvnCommandBufferDrawElements(command_buffer, mDrawPrimitive,
                                     static_cast<NVNindexType>(mFormat), mNumIndices,
                                     nvnBufferGetAddress(&mBufferObj));
    }

    IndexStreamFormat getFormat() const { return mFormat; }
    NVNdrawPrimitive getDrawPrimitive() const { return mDrawPrimitive; }
    u32 getNumIndices() const { return mNumIndices; }
    const NVNbuffer* getBufferObj() const { return &mBufferObj; }

private:
    IndexStreamFormat mFormat;        // 0x08
    NVNdrawPrimitive mDrawPrimitive;  // 0x0c
    GPUMemAddrBase mMemAddr;          // 0x10
    u32 mNumIndices;                  // 0x28
    u32 mIndexSize;                   // 0x2c, in bytes
    NVNbuffer mBufferObj;             // 0x30
};
KSYS_CHECK_SIZE_NX150(IndexStream, 0x60);

}  // namespace agl
