#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
class ListNode;
}  // namespace sead

namespace aal {

class Listener;

/// Debug viewer that collects the current volume of every sound source and can sort and filter the
/// resulting list.
class VolumeViewer : public sead::hostio::Node {
public:
    /// One sound source tracked by the viewer.
    struct VolumeInfo {
        sead::ListNode mListNode;  // 0x00
        sead::SafeString mName;    // 0x10
        u8 _20[0x48];              // 0x20
        f32 mSortValue;            // 0x68
        u8 _6c;                    // 0x6c
        bool mUseListenerGain;     // 0x6d
        u8 _6e[0x13];              // 0x6e
        bool mFixed;               // 0x81
        u8 _82[2];                 // 0x82
        f32 mTimer;                // 0x84
        bool mFiltered;            // 0x88
        u8 _89[3];                 // 0x89
        f32 mChannelGain[3];       // 0x8c
        f32 mVolume[4];            // 0x98
        f32 mScaleFactors[12];     // 0xa8
    };

    /// Display settings used by the viewer itself (visibility of the individual columns and the
    /// decibel thresholds above which a sound source is highlighted).
    struct DispInfo {
        struct Entry {
            u8 _00[0x18];  // 0x00
            u8* mBuffer;   // 0x18
        };

        Entry mEntries[6];   // 0x00
        u8 _c0[0x40];        // 0xc0
        f32 mThresholds[4];  // 0x100
        u8 mFlags;           // 0x110
    };

    enum class FilterMode : s32 {
        IncludeAny = 0,
        IncludeAll = 1,
        ExcludeAny = 2,
        ExcludeAll = 3,
    };

    enum class SortMode : s32 {
        Distance = 0,
        Value = 1,
        Name = 2,
        Channel0 = 3,
        Channel1 = 4,
        Channel2 = 5,
        Channel3 = 6,
    };

    /// Intrusive list of VolumeInfo with access to the raw list nodes, needed for reordering.
    class VolumeInfoList : public sead::OffsetList<VolumeInfo> {
    public:
        sead::ListNode* startNode() const { return mStartEnd.next(); }
        sead::ListNode* endNode() const { return const_cast<sead::ListNode*>(&mStartEnd); }
        sead::ListNode* nodeAt(s32 index) const { return ListImpl::nth(index); }
        VolumeInfo* infoOf(sead::ListNode* node) { return listNodeToObj(node); }
        void moveNodeAfter(sead::ListNode* basis, sead::ListNode* node) {
            ListImpl::erase(node);
            ListImpl::insertAfter(basis, node);
        }
    };

    VolumeViewer() : mHeap(nullptr), mDispInfo(nullptr) {
        mDeferredList.initOffset(0);
        mVolumeList.initOffset(0);
    }
    ~VolumeViewer();

    void finalize();
    void finalizeDispInfo_();
    void calc();
    void updateTotalVolume_(VolumeInfo* info, f32 volume, f32 channel_volume);
    bool filtering_(const sead::SafeStringBase<char>& name) const;
    void sortVolumeInfos_();
    bool isIncludeAnyWords_(const sead::SafeStringBase<char>&,
                            const sead::SafeStringBase<char>&) const;
    bool isIncludeAllWords_(const sead::SafeStringBase<char>&,
                            const sead::SafeStringBase<char>&) const;

private:
    template <typename ShouldMove, typename ContinueWalk>
    void sortVolumeInfosBy_(const ShouldMove& should_move, const ContinueWalk& continue_walk);

    sead::Heap* mHeap;                        // 0x08
    VolumeInfoList mDeferredList;             // 0x10
    VolumeInfoList mVolumeList;               // 0x28
    sead::CriticalSection mCriticalSection;   // 0x40
    bool mEnabled;                            // 0x80
    u8 _81[3];                                // 0x81
    s32 mListenerChannel;                     // 0x84
    s32 mListenerIndex;                       // 0x88
    u8 _8c[4];                                // 0x8c
    f32 mTimerLimit;                          // 0x90
    u8 _94[4];                                // 0x94
    bool mDisplayActive;                      // 0x98
    bool mDisplayTrigger;                     // 0x99
    u8 _9a[2];                                // 0x9a
    f32 mDisplayTime;                         // 0x9c
    f32 mDisplayTimer;                        // 0xa0
    u8 _a4[4];                                // 0xa4
    DispInfo* mDispInfo;                      // 0xa8
    u8 _b0[0x40];                             // 0xb0
    sead::FixedSafeString<64> mFilterString;  // 0xf0
    FilterMode mFilterMode;                   // 0x148
    bool mFilterUppercased;                   // 0x14c
    u8 _14d[3];                               // 0x14d
    u8 _150[8];                               // 0x150
    SortMode mSortMode;                       // 0x158
    s32 mSortOrder;                           // 0x15c
};

template <typename ShouldMove, typename ContinueWalk>
void VolumeViewer::sortVolumeInfosBy_(const ShouldMove& should_move,
                                      const ContinueWalk& continue_walk) {
    if (mVolumeList.size() < 2)
        return;

    sead::ListNode* const end = mVolumeList.endNode();
    sead::ListNode* node = mVolumeList.nodeAt(1);
    if (node == end)
        return;

    do {
        sead::ListNode* next = node->next();
        sead::ListNode* prev = node->prev();
        if (should_move(*mVolumeList.infoOf(prev), *mVolumeList.infoOf(node))) {
            do {
                prev = prev->prev();
            } while (prev != end &&
                     continue_walk(*mVolumeList.infoOf(prev), *mVolumeList.infoOf(node)));
            mVolumeList.moveNodeAfter(prev, node);
        }
        node = next;
    } while (node != end);
}

}  // namespace aal
