#pragma once

#include <Havok/Common/Base/Memory/Allocator/hkMemoryAllocator.h>

class hkFreeListAllocator : public hkMemoryAllocator, public hkMemoryAllocator::ExtendedInterface {
public:
    hkFreeListAllocator();
    ~hkFreeListAllocator() override;

    void init(hkMemoryAllocator* slabAllocator, hkMemoryAllocator* largeAllocator,
              hkMemoryAllocator* internalAllocator);

    void* blockAlloc(int numBytes) override;
    void blockFree(void* p, int numBytes) override;
    void getMemoryStatistics(MemoryStatistics& u) const override;
    int getAllocatedSize(const void* obj, int nbytes) const override;
    void resetPeakMemoryStatistics() override;

    // hkMemoryAllocator::ExtendedInterface
    void garbageCollect() override;
    void incrementalGarbageCollect(int numBlocks) override;
    hkResult setMemorySoftLimit(hk_size_t maxMemory) override;
    hk_size_t getMemorySoftLimit() const override;
    bool canAllocTotal(int numBytes) override;
    hkResult walkMemory(MemoryWalkCallback callback, void* param) override;
    hk_size_t getApproxTotalAllocated() const override;
    void setScrubValues(hkUint32 allocValue, hkUint32 freeValue) override;
    int addToSnapshot(hkMemorySnapshot& snap, int parentId) override;

private:
    // The concrete Havok free list allocator reserves a large pool that is not modelled yet.
    hkUint8 m_padding[0x1570 - sizeof(hkMemoryAllocator) -
                      sizeof(hkMemoryAllocator::ExtendedInterface)];

public:
    hkMemoryAllocator* m_baseAllocator;  // 0x1570
};

static_assert(sizeof(hkFreeListAllocator) == 0x1578);
