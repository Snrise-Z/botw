#pragma once

#include <basis/seadTypes.h>
#include <common/aglGPUMemBlock.h>
#include <nvn/nvn_FuncPtrInline.h>

namespace agl {

// This stand-in intentionally mirrors agl::GPUMemAddrBase from lib/agl's aglGPUMemAddr.h; the
// lib header only declares getAlignmentAddress() (missing the inline body) and declares
// flushCPUCache() non-const, while the original agl computes the address inline and calls
// flushCPUCache() const. lib/agl is a submodule and must not be modified.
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

    void deleteGPUMemBlock() const;
    void flushCPUCache(u64) const;
    void invalidateCPUCache(u64) const;

    bool isValid() const { return mMemoryPool != nullptr; }

private:
    detail::MemoryPool* mMemoryPool = nullptr;
    int mAlignmentAddr = 0;
    GPUMemBlockBase* mMemoryBlock = nullptr;
};

}  // namespace agl
