#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <nvn/nvn.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"

// Declaration for an agl type that is used by the game but is missing from the pinned agl
// submodule. Keep it here until agl gains it upstream.

namespace sead {
class Heap;
}

namespace agl {

class DrawContext;
class VertexBuffer;

class VertexAttribute {
public:
    VertexAttribute();
    virtual ~VertexAttribute();

    /// Reserve one slot per distinct vertex buffer, up to the 16 NVN stream slots.
    void create(u32 num_buffers, sead::Heap* heap);
    void cleanUp();
    /// Bind a vertex buffer stream to an attribute location (0..15, or -1 for an unused input).
    void setVertexStream(s32 index, const VertexBuffer* buffer, u32 stream_index);
    const VertexBuffer* getVertexStream(s32 index, u32* stream_index) const;
    void setUp();
    void destroy();
    void activate(DrawContext* draw_context) const;
    static void disableAttributeAll(DrawContext* draw_context);

private:
    static constexpr s32 cAttributeNum = 16;
    static constexpr u8 cSetUp = 1 << 0;
    static constexpr u8 cOwnsBufferArray = 1 << 1;

    struct Attribute {
        const VertexBuffer* mBuffer = nullptr;
        s8 mStreamIndex = -1;  // Stream within the vertex buffer.
        s8 mBufferIndex = -1;  // Shared NVN stream slot.
    };
    static_assert(sizeof(Attribute) == 0x10);

    Attribute mAttributes[cAttributeNum];                             // 0x008
    sead::Buffer<const VertexBuffer*> mVertexBuffers;                 // 0x108
    sead::BitFlag8 mFlags;                                            // 0x118
    alignas(4) NVNvertexAttribState mAttributeStates[cAttributeNum];  // 0x11c
    alignas(8) NVNvertexStreamState mStreamStates[cAttributeNum];     // 0x160
};
KSYS_CHECK_SIZE_NX150(VertexAttribute, 0x1e0);

}  // namespace agl
