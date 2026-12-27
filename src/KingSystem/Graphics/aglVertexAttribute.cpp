#include "KingSystem/Graphics/aglVertexAttribute.h"

#include <nvn/nvn_FuncPtrInline.h>
#include "KingSystem/Graphics/aglVertexBuffer.h"
#include "common/aglDrawContext.h"

namespace agl {

VertexAttribute::VertexAttribute() = default;

VertexAttribute::~VertexAttribute() {
    cleanUp();
    destroy();
}

void VertexAttribute::cleanUp() {
    for (auto& attribute : mAttributes)
        attribute.mBuffer = nullptr;
    for (auto& buffer : mVertexBuffers)
        buffer = nullptr;
    mFlags.reset(cSetUp);
}

void VertexAttribute::destroy() {
    if (mFlags.isOn(cOwnsBufferArray)) {
        mVertexBuffers.freeBuffer();
        mFlags.makeAllZero();
    }
}

void VertexAttribute::create(u32 num_buffers, sead::Heap* heap) {
    mVertexBuffers.tryAllocBuffer(s32(num_buffers), heap, 8);
    cleanUp();
    mFlags.set(cOwnsBufferArray);
}

// NON_MATCHING: The scan for remaining references keeps a separate flag and advances by
// attribute size. The reverse slot search has a separate return for a reused slot.
void VertexAttribute::setVertexStream(s32 index, const VertexBuffer* buffer, u32 stream_index) {
    if (index == -1)
        return;

    auto& attribute = mAttributes[index];
    if (const auto* previous = attribute.mBuffer) {
        attribute.mBuffer = nullptr;
        // Unbinding leaves stream 1 visible to getVertexStream, unlike a fresh attribute.
        attribute.mStreamIndex = 1;
        bool in_use = false;
        for (const auto& other : mAttributes) {
            if (other.mBuffer == previous) {
                in_use = true;
                break;
            }
        }
        if (!in_use)
            mVertexBuffers[attribute.mBufferIndex] = nullptr;
        attribute.mBufferIndex = -1;
    }

    if (!buffer)
        return;

    attribute.mBuffer = buffer;
    attribute.mStreamIndex = s8(stream_index);
    // Prefer an existing slot, otherwise use the first free slot.
    s32 available = -1;
    for (s32 i = mVertexBuffers.size() - 1; i >= 0; --i) {
        if (mVertexBuffers[i] == buffer) {
            attribute.mBufferIndex = s8(i);
            return;
        }
        if (!mVertexBuffers[i])
            available = i;
    }
    mVertexBuffers[available] = buffer;
    attribute.mBufferIndex = s8(available);
}

const VertexBuffer* VertexAttribute::getVertexStream(s32 index, u32* stream_index) const {
    if (index == -1)
        return nullptr;
    if (stream_index)
        *stream_index = u32(mAttributes[index].mStreamIndex);
    return mAttributes[index].mBuffer;
}

// NON_MATCHING: The defaults and format loops advance pointers and byte offsets rather
// than recomputing the NVN state addresses from a signed attribute index.
void VertexAttribute::setUp() {
    // Keep the paired NVN calls in a loop rather than expanding all 16 pairs.
#pragma clang loop unroll(disable)
    for (s32 i = 0; i < cAttributeNum; ++i) {
        nvnVertexAttribStateSetDefaults(&mAttributeStates[i]);
        nvnVertexStreamStateSetDefaults(&mStreamStates[i]);
    }
    for (s32 i = 0; i < cAttributeNum; ++i) {
        const auto& attribute = mAttributes[i];
        if (!attribute.mBuffer)
            continue;

        const auto& streams = attribute.mBuffer->mStreams;
        const auto get_stream = [&]() -> const auto& {
            const s32 index = attribute.mStreamIndex;
            return streams[u32(index) < VertexBuffer::cStreamNum ? index : 0];
        };
        const auto& stream = get_stream();
        nvnVertexAttribStateSetFormat(&mAttributeStates[i], static_cast<NVNformat>(stream.mFormat),
                                      stream.mOffset);
        nvnVertexAttribStateSetStreamIndex(&mAttributeStates[i], attribute.mBufferIndex);
        if (get_stream().mInstanced)
            nvnVertexStreamStateSetDivisor(&mStreamStates[attribute.mBufferIndex], 1);
    }
    s32 slot = 0;
    for (const auto* buffer : mVertexBuffers) {
        if (buffer)
            nvnVertexStreamStateSetStride(&mStreamStates[slot], buffer->mStride);
        ++slot;
    }
    mFlags.set(cSetUp);
}

void VertexAttribute::activate(DrawContext* draw_context) const {
    NVNcommandBuffer* commands = draw_context->getCommandBuffer()->ToData()->pNvnCommandBuffer;
    nvnCommandBufferBindVertexAttribState(commands, cAttributeNum, mAttributeStates);
    nvnCommandBufferBindVertexStreamState(commands, cAttributeNum, mStreamStates);
    s32 slot = 0;
    for (const auto* buffer : mVertexBuffers) {
        if (buffer) {
            const auto address = nvnBufferGetAddress(&buffer->mBufferObj);
            nvnCommandBufferBindVertexBuffer(commands, slot, address, buffer->getSize());
        }
        ++slot;
    }
}

// The NVN path binds the complete attribute state on activation. The separate disable call
// from DevTools::beginDrawImm does not change any state on this backend.
void VertexAttribute::disableAttributeAll(DrawContext*) {}

}  // namespace agl
