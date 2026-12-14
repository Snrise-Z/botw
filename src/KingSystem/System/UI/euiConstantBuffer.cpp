#include "KingSystem/System/UI/euiConstantBuffer.h"

#include <gfx/nin/seadGraphicsNvn.h>
#include <gfx/seadGraphics.h>
#include <heap/seadHeap.h>
#include <nn/gfx/gfx_MemoryPoolInfo.h>
#include <nn/ui2d/ui2d_DrawInfo.h>

#include "KingSystem/System/UI/euiNwAllocator.h"

namespace eui {

ConstantBuffer::InitConfig::InitConfig()
    : mBuffer0Size(0x100000), mBuffer1Size(0x100000), mFlag(0) {}

ConstantBuffer::ConstantBuffer()
    : nn::gfx::detail::MemoryPoolImpl<nn::gfx::ApiVariationNvn8>(), mGpuBuffer0(), mGpuBuffer1(),
      mMemory(nullptr), mBufferIndex(0), mGpuBuffer0Valid(false), mGpuBuffer1Valid(false) {}

// NON_MATCHING: the compiler reassociates the rounded sum (granularity + buffer 0 instead of
// buffer 0 + buffer 1), keeps the buffer sizes in different registers and drops redundant zero
// stores that the original kept (it zeroes the pool/allocator fields before overwriting them); the
// branches, calls, allocation and stores are identical.
void ConstantBuffer::initialize(sead::Heap* heap, const InitConfig& config) {
    nn::gfx::Device* device =
        static_cast<sead::GraphicsNvn*>(sead::Graphics::instance())->getDevice();

    nn::gfx::MemoryPoolInfo pool_info;
    pool_info.SetDefault();
    pool_info.SetMemoryPoolProperty(nn::gfx::MemoryPoolProperty_CpuUncached |
                                    nn::gfx::MemoryPoolProperty_GpuCached);

    const u64 granularity = GetPoolMemorySizeGranularity(device, pool_info);
    const u64 total_size = config.mBuffer0Size + config.mBuffer1Size;
    const u64 size = (total_size + granularity - 1) & ~(granularity - 1);
    const u64 alignment = GetPoolMemoryAlignment(device, pool_info);

    if (size != 0) {
        mMemory = heap->alloc(size * 2, alignment);
        pool_info.SetPoolMemory(mMemory, size * 2);
        Initialize(device, pool_info);
    }

    if (config.mBuffer0Size != 0) {
        nn::font::GpuBuffer::InitializeArg arg;
        arg.mType = 0x10;
        arg.mSize = config.mBuffer0Size;
        arg.mCount = 2;
        arg.mMemoryPool = this;
        arg.mOffset = 0;
        arg.mAllocateFunction = NwAllocator::ui2dAllocateFunction;
        arg.mHeap = heap;
        arg.mFlag38 = config.mFlag;
        arg.mFlag39 = 0;
        mGpuBuffer0.Initialize(device, arg);
        mGpuBuffer0Valid = true;
    }

    if (config.mBuffer1Size != 0) {
        nn::font::GpuBuffer::InitializeArg arg;
        arg.mType = 0x10;
        arg.mSize = config.mBuffer1Size;
        arg.mCount = 2;
        arg.mMemoryPool = this;
        arg.mOffset = config.mBuffer0Size * 2;
        arg.mAllocateFunction = NwAllocator::ui2dAllocateFunction;
        arg.mHeap = heap;
        arg.mFlag38 = config.mFlag;
        arg.mFlag39 = 0;
        mGpuBuffer1.Initialize(device, arg);
        mGpuBuffer1Valid = true;
    }
}

void ConstantBuffer::setToDrawInfo(nn::ui2d::DrawInfo* draw_info) {
    draw_info->mVertexShaderGpuBuffer = &mGpuBuffer0;
    draw_info->mPixelShaderGpuBuffer = &mGpuBuffer1;
}

void ConstantBuffer::map() {
    if (mGpuBuffer0Valid) {
        mGpuBuffer0.Unmap();
        mGpuBuffer0.SetIndex(mBufferIndex);
        mGpuBuffer0.Map(mBufferIndex);
    }

    if (mGpuBuffer1Valid) {
        mGpuBuffer1.Unmap();
        mGpuBuffer1.SetIndex(mBufferIndex);
        mGpuBuffer1.Map(mBufferIndex);
    }
}

void ConstantBuffer::unmap() {}

}  // namespace eui
