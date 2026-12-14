#include "aal/SpatialCalculatorPool.h"

#include <cstring>
#include <new>

#include <basis/seadNew.h>
#include <codec/seadHashCRC32.h>
#include <heap/seadHeap.h>

#include "aal/SpatialCalculatorFactory.h"

namespace aal {

SpatialCalculatorPool::SpatialCalculatorPool()
    : mNum(0), mEntries(nullptr), mSearchIndex(0), mDirtyCounter(0),
      mFactory(&sDefaultSpatialCalculatorFactory) {}

// NON_MATCHING: the destructor inlines finalize() and its loop counter is kept in a 32-bit form
// instead of the original's 64-bit form. The iteration and body are identical.
SpatialCalculatorPool::~SpatialCalculatorPool() {
    finalize();
}

void SpatialCalculatorPool::initialize(s32 num, sead::Heap* heap,
                                       ISpatialCalculatorFactory* factory) {
    if (mEntries != nullptr)
        return;

    if (factory != nullptr)
        mFactory = factory;

    if (num >= 1) {
        Entry* entries = new (heap, 8, std::nothrow) Entry[num];
        if (entries != nullptr) {
            mNum = num;
            mEntries = entries;
        }
    }

    const u32 entrySize = sizeof(Entry);
    memset(mEntries, 0, mNum * entrySize);
    mNumCreated = 0;

    if (num >= 1) {
        for (s32 i = 0; i < num; i++) {
            SpatialCalculator* calc = mFactory->create(heap);
            if (calc == nullptr)
                break;

            calc->initialize(i, &mDirtyCounter, heap);

            getEntry(i)->calculator = calc;
            getEntry(i)->settingHash = 0;
            mNumCreated++;
        }
    }

    mSearchIndex = 0;
}

// NON_MATCHING: the loop counter is kept in a 32-bit form instead of the original's 64-bit form.
// The iteration and body are identical.
void SpatialCalculatorPool::finalize() {
    if (mEntries == nullptr)
        return;

    Entry* entry = mEntries;
    for (s32 i = mNumCreated; i != 0; --i, entry++) {
        entry->calculator->finalize();
        mFactory->destroy(entry->calculator);
    }

    delete[] mEntries;
    mEntries = nullptr;
    mNum = 0;
}

// NON_MATCHING: the index-based search loops are compiled with a different induction form (forward
// indices with the pool array reloaded) than the original's countdowns over a running pointer. The
// search order, results and side effects are identical.
SpatialCalculator* SpatialCalculatorPool::alloc(const SpatialCalculator::Setting& setting,
                                                bool forceNew) {
    u32 hash = sead::HashCRC32::calcHash(&setting, sizeof(setting));
    if (hash == 0)
        hash = 1;

    if (!forceNew) {
        // Reuse a calculator that is already set up with this setting. Search backwards from
        // the current index and wrap around at the start of the pool.
        for (s32 i = mSearchIndex - 1; i >= 0; i--) {
            Entry& entry = mEntries[i];
            if (entry.settingHash == hash && entry.calculator->hasSetting(setting)) {
                entry.calculator->beginReferred();
                return entry.calculator;
            }
        }
        for (s32 i = mNumCreated - 1; i >= mSearchIndex; i--) {
            Entry& entry = mEntries[i];
            if (entry.settingHash == hash && entry.calculator->hasSetting(setting)) {
                entry.calculator->beginReferred();
                return entry.calculator;
            }
        }
    }

    // Find a free slot, starting at the current index and wrapping around.
    s32 index = -1;
    for (s32 i = mSearchIndex; i < mNumCreated; i++) {
        if (mEntries[i].settingHash == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        for (s32 i = 0; i < mSearchIndex; i++) {
            if (mEntries[i].settingHash == 0) {
                index = i;
                break;
            }
        }
    }
    if (index < 0)
        return nullptr;

    Entry& entry = mEntries[index];
    entry.calculator->setup(setting);
    entry.settingHash = hash;
    mSearchIndex = index + 1 >= mNumCreated ? 0 : index + 1;
    entry.calculator->beginReferred();
    return entry.calculator;
}

void SpatialCalculatorPool::free(SpatialCalculator* calc) {
    if (calc == nullptr)
        return;
    if (mEntries == nullptr)
        return;

    calc->endReferred();
    if (calc->isReferred())
        return;

    calc->reset();
    getEntry(calc->mIndex)->settingHash = 0;
}

void SpatialCalculatorPool::resetDirtyAll() {
    mDirtyCounter++;
    if (mDirtyCounter == 0xffffffff)
        mDirtyCounter = 0;
}

}  // namespace aal
