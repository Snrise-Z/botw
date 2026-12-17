#include "gsys/gsysModelWorkBuffer.h"

#include <common/aglGPUMemBlock.h>
#include <mc/seadCoreInfo.h>
#include <mc/seadWorkerMgr.h>

#include "gsys/gsysORUtil.h"

namespace gsys {

SEAD_SINGLETON_DISPOSER_IMPL(ModelWorkBuffer)

ModelWorkBuffer::~ModelWorkBuffer() {
    mBuffer = nullptr;

    for (CoreBuffer& core_buffer : mCoreBuffers) {
        core_buffer.mDisplayList.deleteGPUMemBlock();

        for (HeapBuffer& heap_buffer : core_buffer.mHeapBuffers) {
            if (heap_buffer.mBegin) {
                delete heap_buffer.mBegin;
                heap_buffer.mBegin = nullptr;
            }
        }
    }
}

// NON_MATCHING: the compiler uses a byte offset as the loop induction variable instead of an
// element index, keeps the loop invariant buffer size in a register instead of reloading it and
// schedules the two allocation paths differently; the allocations, stores and calls are identical.
void ModelWorkBuffer::initialize(u32 heap_buffer_unit_count, void* buffer, u32 buffer_size,
                                 sead::Heap* heap, sead::Heap* hio_heap) {
    mBuffer = buffer;
    mBufferSize = buffer_size;

    const u32 heap_buffer_size = heap_buffer_unit_count << 8;

    if (heap_buffer_size != 0) {
#pragma clang loop unroll(disable)
        for (s32 i = 0; i < cCoreBufferCount; ++i) {
            CoreBuffer& core_buffer = mCoreBuffers[i];
            createDisplayListBuffer(core_buffer, heap);
            core_buffer.mMinFreeSize = buffer_size;
            core_buffer.mHeapBufferSize = heap_buffer_size;

            for (s32 j = 0; j < 2; ++j) {
                u8* scratch_buffer = new (heap, 0x100) u8[heap_buffer_size];
                core_buffer.mHeapBuffers[j].mBegin = scratch_buffer;
                core_buffer.mHeapBuffers[j].mEnd = scratch_buffer;
            }
        }
    } else {
        for (s32 i = 0; i < cCoreBufferCount; ++i) {
            CoreBuffer& core_buffer = mCoreBuffers[i];
            createDisplayListBuffer(core_buffer, heap);
            core_buffer.mMinFreeSize = buffer_size;
            core_buffer.mHeapBufferSize = 0;
            core_buffer.mHeapBuffers[0].mBegin = nullptr;
            core_buffer.mHeapBuffers[0].mEnd = nullptr;
            core_buffer.mHeapBuffers[1].mBegin = nullptr;
            core_buffer.mHeapBuffers[1].mEnd = nullptr;
        }
    }

    mHeapBufferIndex = 1;

    for (s32 i = 0; i < cCoreBufferCount; ++i) {
        CoreBuffer& core_buffer = mCoreBuffers[i];
        core_buffer.mBufferBegin = mBuffer;
        core_buffer.mBufferCursor = mBuffer;
        core_buffer.mBufferCapacity = mBufferSize;
        core_buffer.mHeapBuffers[mHeapBufferIndex].mEnd =
            core_buffer.mHeapBuffers[mHeapBufferIndex].mBegin;
    }

    ORUtil::setNodeMeta(this, ORUtil::Category::Detail, ORUtil::Attribute::Setting, hio_heap);
}

// NON_MATCHING: the compiler uses a 32x32 widening multiply for the division by three and assigns
// the toggled buffer index and the slot base pointers to different registers; the values written
// are identical.
void ModelWorkBuffer::clear(sead::WorkerMgr* worker_mgr) {
    const u32 buffer_size = mBufferSize;
    mHeapBufferIndex = 1 - mHeapBufferIndex;

    if (worker_mgr) {
        const u32 core_buffer_size = (buffer_size / 3) & ~u32(0x3f);
        u8* base = static_cast<u8*>(mBuffer);

        for (CoreBuffer& core_buffer : mCoreBuffers) {
            core_buffer.mBufferBegin = base;
            core_buffer.mBufferCursor = base;
            core_buffer.mBufferCapacity = core_buffer_size;
            core_buffer.mHeapBuffers[mHeapBufferIndex].mEnd =
                core_buffer.mHeapBuffers[mHeapBufferIndex].mBegin;
            base += core_buffer_size;
        }
    } else {
        for (CoreBuffer& core_buffer : mCoreBuffers) {
            core_buffer.mBufferBegin = mBuffer;
            core_buffer.mBufferCursor = mBuffer;
            core_buffer.mBufferCapacity = buffer_size;
            core_buffer.mHeapBuffers[mHeapBufferIndex].mEnd =
                core_buffer.mHeapBuffers[mHeapBufferIndex].mBegin;
        }
    }
}

// NON_MATCHING: the compiler assigns the capacity, cursor and begin fields to different registers
// and loads them in a different order; the two subtractions and the result are identical.
u32 ModelWorkBuffer::getFreeSize(s32 index) const {
    return calcFreeSize(index);
}

void*& ModelWorkBuffer::getBufferPtr(s32 index) {
    return mCoreBuffers[index].mBufferCursor;
}

// NON_MATCHING: the compiler assigns the free size fields to different registers and loads them
// in a different order; the subtractions and the values written are identical.
void ModelWorkBuffer::roundUpBuffer(s32 index, [[maybe_unused]] u32 alignment) {
    CoreBuffer& core_buffer = mCoreBuffers[index];
    core_buffer.mBufferCursor = reinterpret_cast<void*>(
        (reinterpret_cast<uintptr_t>(core_buffer.mBufferCursor) + (cBufferAlignment - 1)) &
        ~static_cast<uintptr_t>(cBufferAlignment - 1));

    const s32 core_index = static_cast<s32>(sead::CoreInfo::getCurrentCoreId());
    CoreBuffer& current_core_buffer = mCoreBuffers[core_index];

    const u32 free_size = calcFreeSize(core_index);
    if (free_size < current_core_buffer.mMinFreeSize)
        current_core_buffer.mMinFreeSize = free_size;
    if (free_size < current_core_buffer.mMinHeapFreeSize)
        current_core_buffer.mMinHeapFreeSize = calcHeapFreeSize(core_index);
}

// NON_MATCHING: the compiler copies the three fields of the display list address in the opposite
// order; the value returned is identical.
agl::GPUMemAddr<u8> ModelWorkBuffer::lockAndBeginUseDisplayListBuffer() {
    mCS.lock();
    return mCoreBuffers[static_cast<s32>(sead::CoreInfo::getCurrentCoreId())].mDisplayList;
}

void ModelWorkBuffer::unlockAndEndUseDisplayListBuffer() {
    mCS.unlock();
}

u32 ModelWorkBuffer::getDisplayListBufferSize() const {
    return cDisplayListBufferSize;
}

}  // namespace gsys
