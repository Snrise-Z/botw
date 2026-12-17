#include "KingSystem/Resource/resCompactedHeap.h"

#include <math/seadMathCalcCommon.h>

#include <cstring>
#include <new>

namespace ksys::res {

namespace {
constexpr u32 cMagicFree = 0xd15ab1ed;
constexpr u32 cMagicAllocated = 0xad000d1e;

// Relative (byte) offset between two blocks, or 0 if the target is null.
inline u32 relativeOffset(const void* base, const void* target) {
    return target ? static_cast<u32>(reinterpret_cast<const u8*>(target) -
                                     reinterpret_cast<const u8*>(base)) :
                    0;
}
}  // namespace

// NON_MATCHING: codegen only. sead::log2 is lowered to a shift loop (the original
// inlines a branchless bit scan) and the node-linking loop is unrolled differently.
CompactedHeap::CompactedHeap(const sead::SafeString& name, void* buffer, size_t size, u32 count) {
    mSizeLog2 = 0;
    mFlags &= 0xfc;

    memset(&mAllocatedIndex, 0, 0x5cd0);

    mCompactionCount = 0;
    mEntryCapacity = 0;
    mEntries = nullptr;
    mLastBlock = nullptr;
    mBlockFirst = nullptr;
    mBlockMid = nullptr;
    mNodes = nullptr;
    mFreeNodeList = nullptr;

    mHeapLock.construct(nullptr,
                        sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified);
    mBufLock.construct(nullptr,
                       sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified);
    mFreeLock.construct(nullptr,
                        sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified);
    mUsedSize = 0;
    mName.construct();

    mHeapLock->lock();

    mState = 3;
    mActiveEntryCount = 0;
    mCompactionCount.exchange(0);
    mCompactionBuffer = nullptr;
    mSize = 0;

    auto* entries = reinterpret_cast<Entry*>(reinterpret_cast<u8*>(buffer) + sizeof(CompactedHeap));
    const u32 entry_count = count * 2;
    if (entry_count != 0) {
        for (u32 i = 0; i < entry_count; ++i)
            new (entries + i) Entry;

        if (entries != nullptr && static_cast<s32>(entry_count) > 0) {
            mEntryCapacity = entry_count;
            mEntries = entries;
        }
    }

    auto* nodes = reinterpret_cast<Node*>(entries + entry_count);
    if (count > 0 && nodes != nullptr) {
        mFreeNodeList = nodes;
        if (count > 1) {
            for (u32 i = 0; i < count - 1; ++i)
                nodes[i].mNext = &nodes[i + 1];
        }
        nodes[count - 1].mNext = nullptr;
        mNodes = nodes;
        mFreeEntries.setBuffer(static_cast<s32>(count), nodes + count);
    }

    // The free entry buffer directly follows the node list.
    auto* block_first = reinterpret_cast<Block*>(reinterpret_cast<void**>(nodes + count) + count);
    mBlockFirst = block_first;
    mBlockMid = reinterpret_cast<Block*>(reinterpret_cast<u8*>(block_first) + sizeof(Block));
    mLastBlock = reinterpret_cast<Block*>(reinterpret_cast<u8*>(buffer) + size - sizeof(Block));

    const u64 remaining =
        (reinterpret_cast<u8*>(buffer) + size) - reinterpret_cast<u8*>(block_first);
    mSizeLog2 = sead::log2(remaining);

    mName->operator=(name);
    mUsedSize = 0;
    mFreeSize = mBlockMid->mSize;

    initFreeLists();

    mHeapLock->unlock();
}

// The locks and the name are placement-constructed in the constructor. Their
// destructors are therefore invoked here explicitly (and non-virtually, matching
// the original) instead of relying on the members' implicit destruction.
CompactedHeap::~CompactedHeap() {
    mFreeLock.ref().sead::CriticalSection::~CriticalSection();
    mBufLock.ref().sead::CriticalSection::~CriticalSection();
    mHeapLock.ref().sead::CriticalSection::~CriticalSection();
}

// NON_MATCHING: codegen only. The zero temporary used by the free-list helpers is
// rematerialised/scheduled differently; the instruction sequence is otherwise identical.
void CompactedHeap::initFreeLists() {
    mHeapLock->lock();
    mFreeLock->lock();

    const u64 zero = 0;

    FreeListBuckets* buckets = &mFreeListBuckets;
    memset(&mFreeListIndex, 0, sizeof(mFreeListIndex));
    buckets->setPointer(zero);

    memset(&mAllocatedIndex, 0,
           sizeof(mAllocatedIndex.mRootBitmap) + sizeof(mAllocatedIndex.mSubBitmaps));
    fillAddressIndexHeads(mAllocatedIndex.mBuckets, zero);

    memset(&mFreeIndex, 0, sizeof(mFreeIndex.mRootBitmap) + sizeof(mFreeIndex.mSubBitmaps));
    fillAddressIndexHeads(mFreeIndex.mBuckets, zero);

    Block* block = mBlockFirst;
    if (mFlags & 2)
        checkFreeLists();
    block->mMagic = cMagicFree;
    block->mIndexNext = 0;
    block->mIndexPrev = 0;
    block->mFreeNext = 0;
    block->mFreePrev = 0;
    block->mFlags = 0;
    if (mFlags & 2)
        checkFreeLists();

    block = mLastBlock;
    if (mFlags & 2)
        checkFreeLists();
    block->mMagic = cMagicFree;
    block->mIndexNext = 0;
    block->mIndexPrev = 0;
    block->mFreeNext = 0;
    block->mFreePrev = 0;
    block->mFlags = 0;
    if (mFlags & 2)
        checkFreeLists();

    block = mBlockMid;
    if (mFlags & 2)
        checkFreeLists();
    block->mMagic = cMagicFree;
    block->mIndexNext = 0;
    block->mIndexPrev = 0;
    block->mFreeNext = 0;
    block->mFreePrev = 0;
    block->mFlags = 0;
    if (mFlags & 2)
        checkFreeLists();

    mBlockFirst->mMagic = cMagicAllocated;
    mLastBlock->mMagic = cMagicAllocated;

    mBlockFirst->mPrevOffset = relativeOffset(mBlockFirst, mLastBlock);
    mBlockFirst->mSize = relativeOffset(mBlockFirst, mBlockMid);
    mBlockMid->mPrevOffset = relativeOffset(mBlockMid, mBlockFirst);
    mBlockMid->mSize = relativeOffset(mBlockMid, mLastBlock);
    mLastBlock->mPrevOffset = relativeOffset(mLastBlock, mBlockMid);
    mLastBlock->mSize = relativeOffset(mLastBlock, mBlockFirst);

    block = mBlockFirst;
    if (mFlags & 2)
        checkFreeLists();
    addToFreeList(block);
    addToAddressIndex(block);
    if (mFlags & 2)
        checkFreeLists();

    block = mBlockMid;
    if (mFlags & 2)
        checkFreeLists();
    addToFreeList(block);
    addToAddressIndex(block);
    if (mFlags & 2)
        checkFreeLists();

    block = mLastBlock;
    if (mFlags & 2)
        checkFreeLists();
    addToFreeList(block);
    addToAddressIndex(block);
    if (mFlags & 2)
        checkFreeLists();

    mUsedSize = 0;
    mFreeSize = mBlockMid->mSize;

    mFreeLock->unlock();
    mHeapLock->unlock();
}

[[gnu::noinline]] void CompactedHeap::FreeListBucket::setPointer(const u64& value) {
    for (u32 i = 0; i < 32; ++i)
        mHeads[i] = value;
}

[[gnu::noinline]] void CompactedHeap::AddressIndexBucket::setPointer(const u64& value) {
    for (u32 i = 0; i < 32; ++i)
        mHeads[i] = value;
}

[[gnu::noinline]] void CompactedHeap::FreeListBuckets::setPointer(const u64& value) {
    for (u32 i = 0; i < 27; ++i)
        mBuckets[i].setPointer(value);
}

void CompactedHeap::fillAddressIndexHeads(AddressIndexBucket* buckets, const u64& value) {
    for (u32 i = 0; i < 32; ++i)
        buckets[i].setPointer(value);
}

CompactedHeap* CompactedHeap::create(const sead::SafeString& name, void* buffer, size_t buffer_size,
                                     u32 count) {
    return new (buffer) CompactedHeap(name, buffer, buffer_size, count);
}

void CompactedHeap::destroy() {
    mHeapLock->lock();
    mFreeLock->lock();
    this->~CompactedHeap();
    mFreeLock->unlock();
    mHeapLock->unlock();
}

bool CompactedHeap::setBuffer(void* buffer, size_t size) {
    mBufLock->lock();

    bool ret = false;
    if (mState == 3) {
        mActiveEntryCount = 0;
        mCompactionCount.exchange(0);
        mCompactionBuffer = buffer;
        mSize = size;
        ret = true;
    }

    mBufLock->unlock();
    return ret;
}

void CompactedHeap::incrementCompactionCount() {
    mCompactionCount.increment();
}

bool CompactedHeap::compact() {
    mBufLock->lock();

    bool ret = true;
    switch (mState) {
    case 0:
        copyBlocks();
        break;
    case 1:
        relocateBlocks();
        break;
    case 2:
        finishCompaction();
        break;
    case 3:
        ret = false;
        if (mCompactionBuffer != nullptr && beginCompaction()) {
            copyBlocks();
            ret = true;
        }
        break;
    }

    mBufLock->unlock();
    return ret;
}

}  // namespace ksys::res
