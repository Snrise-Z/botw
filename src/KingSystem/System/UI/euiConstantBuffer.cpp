#include "KingSystem/System/UI/euiConstantBuffer.h"

namespace eui {

ConstantBuffer::InitConfig::InitConfig()
    : mBuffer0Size(0x100000), mBuffer1Size(0x100000), mFlag(0) {}

ConstantBuffer::ConstantBuffer()
    : nn::gfx::detail::MemoryPoolImpl<nn::gfx::ApiVariationNvn8>(), mGpuBuffer0(), mGpuBuffer1(),
      mMemory(nullptr), mBufferIndex(0), mGpuBuffer0Valid(false), mGpuBuffer1Valid(false) {}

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
