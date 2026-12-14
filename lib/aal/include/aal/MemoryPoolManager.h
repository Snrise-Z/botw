#pragma once

#include <basis/seadTypes.h>
#include <container/seadFreeList.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

class MemoryPool;

/// Owns the memory pools that back the audio system's allocations and services the attach and
/// detach requests issued against them.
class MemoryPoolManager {
public:
    MemoryPoolManager();
    virtual ~MemoryPoolManager();

    void requestAttachMemoryPool(MemoryPool* pool);
    void requestAttachMemoryPool(MemoryPool* pool, void* memory, u64 size);
    bool requestDetachMemoryPool(MemoryPool* pool);
    void waitForDetachMemoryPool(MemoryPool* pool);

    void flushMemoryPoolAcquireRequest();
    void flushMemoryPoolReleaseRequest();

private:
    static constexpr s32 cNumMemoryPoolMax = 256;
    static constexpr s32 cMemoryPoolEntrySize = 0x78;

    sead::OffsetList<MemoryPool> mAttachRequestList;   // 0x08
    sead::OffsetList<MemoryPool> mReleaseRequestList;  // 0x20
    sead::CriticalSection mCriticalSection;            // 0x38
    sead::ListImpl mPoolList;                          // 0x78
    sead::FreeList mFreeList;                          // 0x90
    s32 mMaxNum;                                       // 0xa0

    /// Backing storage for the free list: cNumMemoryPoolMax nodes of cMemoryPoolEntrySize each.
    u8 mWork[cNumMemoryPoolMax * cMemoryPoolEntrySize];  // 0xa4
};
KSYS_CHECK_SIZE_NX150(MemoryPoolManager, 0x78a8);

}  // namespace aal
