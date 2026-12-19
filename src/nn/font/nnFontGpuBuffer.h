#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::font {

/// A GPU buffer that holds data uploaded to the device. The nnware font module only ships
/// font_Util.h, so the parts of the class used by the decompiled eui code are declared here.
class GpuBuffer {
public:
    /// Arguments describing how the buffer's memory should be set up.
    struct InitializeArg {
        u32 mType;                                                                // 0x00
        u64 mSize;                                                                // 0x08
        u32 mCount;                                                               // 0x10
        nn::gfx::detail::MemoryPoolImpl<nn::gfx::ApiVariationNvn8>* mMemoryPool;  // 0x18
        u64 mOffset;                                                              // 0x20
        void* (*mAllocateFunction)(u64, u64, void*);                              // 0x28
        sead::Heap* mHeap;                                                        // 0x30
        u8 mFlag38;                                                               // 0x38
        u8 mFlag39;                                                               // 0x39
        u8 _3a[6];                                                                // 0x3a
    };
    KSYS_CHECK_SIZE_NX150(InitializeArg, 0x40);

    GpuBuffer()
        : mFlags(0), mBuffers(nullptr), mSize(0), mAlignment(1), mCount(0), mMapIndex(-1),
          mIndex(0), mMappedPtr(nullptr) {}

    bool Initialize(nn::gfx::TDevice<nn::gfx::ApiVariationNvn8>* device, const InitializeArg& arg);
    void Map(s32 index);
    void Unmap();

    void SetIndex(s32 index) { mIndex = index; }

private:
    u32 mFlags;        // 0x00
    u32 _04;           // 0x04
    void* mBuffers;    // 0x08
    u64 mSize;         // 0x10
    u64 mAlignment;    // 0x18
    u32 mCount;        // 0x20
    s32 mMapIndex;     // 0x24
    s32 mIndex;        // 0x28
    void* mMappedPtr;  // 0x30
    void* mFencePtr;   // 0x38
};
KSYS_CHECK_SIZE_NX150(GpuBuffer, 0x40);

}  // namespace nn::font
