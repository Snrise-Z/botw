#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <thread/seadCriticalSection.h>

#include <common/aglGPUMemAddr.h>
#include <common/aglGPUMemBlock.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
class WorkerMgr;
}  // namespace sead

namespace gsys {

/// The shared work buffer that model draw objects write their per-frame data into.
///
/// The buffer handed to initialize() is split between the rendering cores; every core also gets
/// its own display list buffer and a double buffered scratch buffer.
class ModelWorkBuffer : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ModelWorkBuffer)

public:
    ModelWorkBuffer() = default;
    virtual ~ModelWorkBuffer();

    /// Takes ownership of \a buffer (\a buffer_size bytes) and creates the per-core display list
    /// and scratch buffers. \a heap_buffer_unit_count is the scratch buffer size in 256-byte units.
    void initialize(u32 heap_buffer_unit_count, void* buffer, u32 buffer_size, sead::Heap* heap,
                    sead::Heap* hio_heap);

    /// Resets the buffer state for the next frame. When \a worker_mgr is set, the buffer is split
    /// evenly between the rendering cores.
    void clear(sead::WorkerMgr* worker_mgr);

    /// Returns a reference to the write cursor of the work buffer of \a index.
    void*& getBufferPtr(s32 index);

    /// Returns the number of bytes that are still free in the work buffer of \a index.
    u32 getFreeSize(s32 index) const;

    /// Aligns the write cursor of the work buffer of \a index before it is used.
    void roundUpBuffer(s32 index, u32 alignment);

    /// Locks the work buffer and returns the display list buffer of the current core. The work
    /// buffer stays locked until unlockAndEndUseDisplayListBuffer() is called.
    agl::GPUMemAddr<u8> lockAndBeginUseDisplayListBuffer();

    /// Unlocks the work buffer again.
    void unlockAndEndUseDisplayListBuffer();

    /// Returns the size of the display list buffer that lockAndBeginUseDisplayListBuffer() returns.
    u32 getDisplayListBufferSize() const;

private:
    static constexpr s32 cCoreBufferCount = 3;
    static constexpr u32 cDisplayListBufferSize = 0x800;
    static constexpr u32 cBufferAlignment = 0x20;

    /// A double buffered scratch buffer of one rendering core.
    struct HeapBuffer {
        u8* mBegin;  // 0x00
        u8* mEnd;    // 0x08
    };

    /// The work buffer, display list buffer and scratch buffers of one rendering core.
    struct CoreBuffer {
        void* mBufferBegin;                // 0x00
        void* mBufferCursor;               // 0x08
        u32 mBufferCapacity;               // 0x10
        u32 mMinFreeSize;                  // 0x14
        agl::GPUMemAddr<u8> mDisplayList;  // 0x18
        HeapBuffer mHeapBuffers[2];        // 0x30
        u32 mHeapBufferSize;               // 0x50
        u32 mMinHeapFreeSize;              // 0x54
    };
    KSYS_CHECK_SIZE_NX150(CoreBuffer, 0x58);

    u32 calcFreeSize(s32 index) const {
        const CoreBuffer& core_buffer = mCoreBuffers[index];
        const u8* cursor = static_cast<const u8*>(core_buffer.mBufferCursor);
        const u8* begin = static_cast<const u8*>(core_buffer.mBufferBegin);
        return core_buffer.mBufferCapacity - static_cast<u32>(cursor - begin);
    }

    u32 calcHeapFreeSize(s32 index) const {
        const CoreBuffer& core_buffer = mCoreBuffers[index];
        const HeapBuffer& heap_buffer = core_buffer.mHeapBuffers[mHeapBufferIndex];
        const u8* begin = static_cast<const u8*>(heap_buffer.mBegin);
        const u8* end = static_cast<const u8*>(heap_buffer.mEnd);
        return core_buffer.mHeapBufferSize - static_cast<u32>(end - begin);
    }

    void createDisplayListBuffer(CoreBuffer& core_buffer, sead::Heap* heap) {
        auto* block = new (heap, 8) agl::GPUMemBlock<u8>;
        block->allocBuffer_(cDisplayListBufferSize, heap, 0x40,
                            agl::MemoryAttribute::CommandMemory);
        static_cast<agl::GPUMemAddrBase&>(core_buffer.mDisplayList) =
            agl::GPUMemAddrBase(*block, 0);
        core_buffer.mDisplayList.invalidateCPUCache(cDisplayListBufferSize);
    }

    void* mBuffer = nullptr;                    // 0x28
    u32 mBufferSize = 0;                        // 0x30
    CoreBuffer mCoreBuffers[cCoreBufferCount];  // 0x38
    u8 mHeapBufferIndex;                        // 0x140
    sead::CriticalSection mCS;                  // 0x148
};
KSYS_CHECK_SIZE_NX150(ModelWorkBuffer, 0x188);

}  // namespace gsys
