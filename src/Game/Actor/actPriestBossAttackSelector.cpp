#include "Game/Actor/actPriestBossAttackSelector.h"

#include <basis/seadNew.h>

namespace sead {
// This sead revision only declares ListImpl::moveAfter, so provide it here to keep it inlinable.
void ListImpl::moveAfter(ListNode* basis, ListNode* n) {
    n->erase_();
    basis->insertBack_(n);
}
}  // namespace sead

namespace uking::act {

// NON_MATCHING: the zeroing stores for the pointer and integer members are scheduled in a
// different order; the values written and the vptr set-up are identical. No decomp.me scratch is
// needed as this is only a scheduling difference.
PriestBossAttackSelector::PriestBossAttackSelector() {
    mFreeList = nullptr;
    mEntryPool = nullptr;
    mEntryPoolCount = 0;
    mSortMode = 0;
}

// NON_MATCHING: register allocation and the stack frame layout differ (the loop cursor and the
// next node are kept in different registers), so a few extra instructions are emitted; the
// unlinking and free-list threading are identical. This also covers the deleting destructor.
// No decomp.me scratch is needed as this is only a register-allocation difference.
PriestBossAttackSelector::~PriestBossAttackSelector() {
    if (!mEntryPool)
        return;

    for (sead::ListNode* node = mStartEnd.next(); node != &mStartEnd;) {
        sead::ListNode* next = node->next();
        erase(node);
        Entry* entry = entryFromNode(node);
        entry->nextFree() = mFreeList;
        mFreeList = entry;
        node = next;
    }

    if (mEntryPool)
        operator delete[](mEntryPool);

    mEntryPoolCount = 0;
    mFreeList = nullptr;
    mEntryPool = nullptr;
}

// NON_MATCHING: the pool element stride is kept in a callee-saved register instead of being
// rematerialised, so one extra callee-saved register is saved; the pool layout and the
// free-list threading are identical. No decomp.me scratch is needed as this is only a
// register-allocation difference.
bool PriestBossAttackSelector::allocEntryPool(const InitArg& arg, sead::Heap* heap) {
    mSortMode = arg.sortMode;

    const s32 count = arg.entryCount;
    if (count > 0) {
        Entry* pool = reinterpret_cast<Entry*>(sead::AllocBuffer(count * sizeof(Entry), heap, 8));
        if (pool) {
            mFreeList = pool;
            for (s32 i = 0; i < count - 1; ++i)
                pool[i].nextFree() = &pool[i + 1];
            pool[count - 1].nextFree() = nullptr;

            mEntryPool = pool;
            mEntryPoolCount = count;
        }
    }

    return true;
}

// NON_MATCHING: register allocation and code layout differ (the candidate/delegate addresses are
// materialised differently, the averaging loop is ordered differently and the two sort blocks are
// emitted in the opposite order), making the function slightly larger; the sampling and the
// descending insertion-sort are identical. No decomp.me scratch is needed as these are only
// codegen differences.
void PriestBossAttackSelector::sampleAndSortEntries() {
    Entry* entry = entryFromNode(mStartEnd.next());
    Entry* end = entryFromNode(&mStartEnd);
    while (entry != end) {
        sead::ListNode* next = entry->mListNode.next();

        if (entry->mWeightFn) {
            entry->mWeight = entry->mWeightFn();
            entry->mSamples.pushBack(entry->mWeight);

            f32 average = 0.0f;
            if (entry->mSamples.size() > 0) {
                for (s32 i = 0; i < entry->mSamples.size(); ++i)
                    average += entry->mSamples[i];
                average /= entry->mSamples.size();
            }
            entry->mAverageWeight = average;
        }

        entry = entryFromNode(next);
    }

    auto sortByWeight = [this](f32 Entry::* weight) {
        if (size() < 2)
            return;

        for (sead::ListNode* node = nth(1); node != &mStartEnd;) {
            sead::ListNode* next = node->next();
            sead::ListNode* prev = node->prev();

            if (entryFromNode(prev)->*weight < entryFromNode(node)->*weight) {
                sead::ListNode* pos = prev->prev();
                while (pos != &mStartEnd &&
                       entryFromNode(pos)->*weight < entryFromNode(node)->*weight)
                    pos = pos->prev();

                moveAfter(pos, node);
            }

            node = next;
        }
    };

    if (mSortMode == 0)
        sortByWeight(&Entry::mWeight);
    else if (mSortMode == 1)
        sortByWeight(&Entry::mAverageWeight);
}

}  // namespace uking::act
