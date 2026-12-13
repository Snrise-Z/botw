#pragma once

#include <cstddef>

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadRingBuffer.h>
#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::act {

/// Picks an attack for the Priest Boss by sampling the score of every candidate
/// attack and keeping the candidates ordered by score.
class PriestBossAttackSelector : public sead::ListImpl {
    SEAD_RTTI_BASE(PriestBossAttackSelector)
public:
    struct InitArg {
        /// Which score to sort by: 0 = latest sample, 1 = average of recent samples.
        s32 sortMode;    // 0x00
        s32 entryCount;  // 0x04
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x8);

    PriestBossAttackSelector();
    virtual ~PriestBossAttackSelector();

    /// Allocates the pool the candidate attacks are carved out of.
    bool allocEntryPool(const InitArg& arg, sead::Heap* heap);

    /// Updates every candidate's score and sorts the list by it.
    void sampleAndSortEntries();

private:
    /// A candidate attack.
    struct Entry {
        /// Recent scores. The first word doubles as the free-list link while the entry is unused.
        sead::FixedRingBuffer<f32, 150> mSamples;  // 0x00
        /// Produces the current score for this attack; an unbound delegate for unavailable attacks.
        sead::AnyDelegateR<f32> mWeightFn;  // 0x270
        s32 mAttackType;                    // 0x290
        s32 _294;                           // 0x294
        f32 mWeight;                        // 0x298
        f32 mAverageWeight;                 // 0x29c
        sead::ListNode mListNode;           // 0x2a0

        Entry*& nextFree() { return *reinterpret_cast<Entry**>(this); }
        Entry* nextFree() const { return *reinterpret_cast<Entry* const*>(this); }
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x2b0);

    static Entry* entryFromNode(sead::ListNode* node) {
        return reinterpret_cast<Entry*>(reinterpret_cast<u8*>(node) - offsetof(Entry, mListNode));
    }

    Entry* mFreeList = nullptr;   // 0x20
    Entry* mEntryPool = nullptr;  // 0x28
    s32 mEntryPoolCount = 0;      // 0x30
    s32 _34;                      // 0x34
    s32 mSortMode = 0;            // 0x38
};
KSYS_CHECK_SIZE_NX150(PriestBossAttackSelector, 0x40);

}  // namespace uking::act
