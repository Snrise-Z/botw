#pragma once

#include <basis/seadTypes.h>
#include <common/aglGPUMemBlock.h>
#include <nvn/nvn_FuncPtrInline.h>

namespace agl {

// Stand-in for the agl GPUMemAddrBase, whose implementation is inline in the original agl.
// The lib/agl stub only declares getAlignmentAddress() as returning u32 and is missing the
// inline body, so provide it here (lib/agl must not be modified).
class GPUMemAddrBase {
public:
    GPUMemAddrBase() = default;
    GPUMemAddrBase(const GPUMemAddrBase& other, int alignmentOffset)
        : mMemoryPool(other.mMemoryPool), mAlignmentAddr(other.mAlignmentAddr + alignmentOffset),
          mMemoryBlock(other.mMemoryBlock) {}
    GPUMemAddrBase(const GPUMemBlockBase& memBlock, u64 offset);

    u8* getAlignmentAddress() const {
        void* addr = mMemoryPool;
        if (addr != nullptr)
            addr = nvnMemoryPoolMap(reinterpret_cast<const NVNmemoryPool*>(addr));

        return reinterpret_cast<u8*>(addr) + static_cast<u32>(mAlignmentAddr);
    }

    void flushCPUCache(u64) const;
    void invalidateCPUCache(u64) const;

private:
    detail::MemoryPool* mMemoryPool = nullptr;
    int mAlignmentAddr = 0;
    GPUMemBlockBase* mMemoryBlock = nullptr;
};

template <typename T>
class GPUMemAddr : public GPUMemAddrBase {};

}  // namespace agl
