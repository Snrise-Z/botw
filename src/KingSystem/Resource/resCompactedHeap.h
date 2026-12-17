#pragma once

#include "KingSystem/Utils/Types.h"

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include <prim/seadStorageFor.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>

namespace ksys::res {

class TextureHandleMgr;

// Allocator used by the resource system to keep resource data together in one
// buffer so that it can be relocated ("compacted") when memory runs out.
class CompactedHeap {
public:
    static CompactedHeap* tryCreate(const sead::SafeString& name, void* buffer, size_t buffer_size,
                                    u32 count);
    static CompactedHeap* create(const sead::SafeString& name, void* buffer, size_t buffer_size,
                                 u32 count);

    void destroy();

    // Drives one step of the compaction state machine.
    bool compact();

    // Sets the destination buffer that compact() copies data into.
    bool setBuffer(void* buffer, size_t size);

    void incrementCompactionCount();

    /// Rebuilds the free lists and the address index after a compaction step.
    void rebuildFreeLists(const sead::SafeString& name, bool flag);

private:
    friend class TextureHandleMgr;
    friend class ResourceMgrTask;

    virtual ~CompactedHeap();

    CompactedHeap(const sead::SafeString& name, void* buffer, size_t size, u32 count);

    void initFreeLists();

    // Both the free lists and the address index are two-level bitmaps (a root bit per bucket
    // and one bit per sub-bucket) whose set bits point at the head of a block list. Every
    // (root, sub-bucket) pair owns one list head, so each root bucket holds 32 heads.
    struct FreeListBucket {
        u64 mHeads[32];  // 0x000
        void setPointer(const u64& value);
    };

    struct FreeListBuckets {
        FreeListBucket mBuckets[27];  // 0x000
        void setPointer(const u64& value);
    };

    struct AddressIndexBucket {
        u64 mHeads[32];  // 0x000
        void setPointer(const u64& value);
    };

    struct AddressIndex {
        u32 mRootBitmap;                  // 0x000
        u32 mSubBitmaps[32];              // 0x004
        AddressIndexBucket mBuckets[32];  // 0x088
    };

    struct FreeListIndex {
        u32 mRootBitmap;         // 0x000
        u32 mBucketBitmaps[27];  // 0x004
    };

    // A physical block in the heap. The size doubles as the distance to the next
    // block, while the free list and address index use relative offsets as links.
    struct Block {
        u32 mMagic;       // 0x00
        u32 mSize;        // 0x04
        u32 mPrevOffset;  // 0x08
        u32 mIndexNext;   // 0x0c
        u32 mIndexPrev;   // 0x10
        u32 mFreeNext;    // 0x14
        u16 mFreePrev;    // 0x18
        u16 mFlags;       // 0x1a
        u8 mOwner;        // 0x1c
        u8 mState;        // 0x1d
        u16 mHeaderSize;  // 0x1e
    };

    // Descriptor node used to track a chunk of managed data during compaction.
    struct Node {
        Node* mNext;   // 0x00
        u64 mData;     // 0x08
        u32 mField10;  // 0x10
        u16 mField14;  // 0x14
        u8 mField16;   // 0x16
        u8 mState;     // 0x17
        u32 mField18;  // 0x18
    };

    // Per-allocation bookkeeping slot referenced by the node list.
    struct Entry {
        Entry()
            : mState(0), mBlock(nullptr), mDest(nullptr), mField18(0), mFlags(0), mField1c(0),
              mField20(0), mField24(0), mField28(0), mField2c(0), mField30(0), mField34(0),
              mField38(0), mField3c(0),
              mCS(nullptr, sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified) {}

        u32 mState;                 // 0x00
        u32 _04;                    // 0x04
        Block* mBlock;              // 0x08
        void* mDest;                // 0x10
        u16 mField18;               // 0x18
        u8 mFlags;                  // 0x1a
        u8 _1b;                     // 0x1b
        u32 mField1c;               // 0x1c
        u32 mField20;               // 0x20
        u32 mField24;               // 0x24
        u32 mField28;               // 0x28
        u32 mField2c;               // 0x2c
        u32 mField30;               // 0x30
        u32 mField34;               // 0x34
        u32 mField38;               // 0x38
        u32 mField3c;               // 0x3c
        sead::CriticalSection mCS;  // 0x40
    };

    static void fillAddressIndexHeads(AddressIndexBucket* buckets, const u64& value);

    // Debug-only validation of the free lists, enabled by a flag.
    void checkFreeLists();

    // Inserts a block into the free list / the address index.
    void addToFreeList(Block* block);
    void addToAddressIndex(Block* block);

    // Steps of the compaction state machine driven by compact().
    bool beginCompaction();
    void copyBlocks();
    bool relocateBlocks();
    bool finishCompaction();

    u8 mSizeLog2;  // 0x008
    u8 mFlags;     // 0x009
    u8 _00a[6];    // 0x00a

    AddressIndex mAllocatedIndex;      // 0x010
    AddressIndex mFreeIndex;           // 0x2098
    FreeListIndex mFreeListIndex;      // 0x4120
    FreeListBuckets mFreeListBuckets;  // 0x4190

    u32 mState;                          // 0x5c90
    sead::Atomic<u32> mCompactionCount;  // 0x5c94
    void* mCompactionBuffer;             // 0x5c98
    u32 mSize;                           // 0x5ca0
    u32 _5ca4;                           // 0x5ca4
    u32 mEntryCapacity;                  // 0x5ca8
    u32 _5cac;                           // 0x5cac
    Entry* mEntries;                     // 0x5cb0
    u32 mActiveEntryCount;               // 0x5cb8
    u32 _5cbc;                           // 0x5cbc
    sead::PtrArrayImpl mFreeEntries;     // 0x5cc0
    Node* mFreeNodeList;                 // 0x5cd0
    Node* mNodes;                        // 0x5cd8
    Block* mBlockMid;                    // 0x5ce0
    Block* mBlockFirst;                  // 0x5ce8
    Block* mLastBlock;                   // 0x5cf0

    sead::StorageFor<sead::CriticalSection> mHeapLock;  // 0x5cf8
    sead::StorageFor<sead::CriticalSection> mBufLock;   // 0x5d38
    sead::StorageFor<sead::CriticalSection> mFreeLock;  // 0x5d78

    u32 mUsedSize;  // 0x5db8
    u32 mFreeSize;  // 0x5dbc

    sead::StorageFor<sead::SafeStringBase<char>> mName;  // 0x5dc0
};

KSYS_CHECK_SIZE_NX150(CompactedHeap, 0x5dd0);

}  // namespace ksys::res
