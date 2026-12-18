#pragma once

#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {
class Handle;
class LoadRequest;
}  // namespace ksys::res

namespace ksys {

class StatisticsMgr {
    SEAD_SINGLETON_DISPOSER(StatisticsMgr)

public:
    /// One statistics type (e.g. forest_density). Loads up to four sub-region files.
    class Stats {
    public:
        sead::ListNode mListNode;         // 0x00
        sead::SafeString mName;           // 0x10
        void* mBoxes[4];                  // 0x20
        res::Handle* mStatsHandles[4];    // 0x40
        res::Handle* mAgstatsHandles[4];  // 0x60
        u8 mType;                         // 0x80
        bool mEnabled;                    // 0x81
        bool mIsAoc;                      // 0x82
    };
    KSYS_CHECK_SIZE_NX150(Stats, 0x88);

    /// Node used to track an in-flight load request. Pooled by the manager.
    struct LoadRequest {
        union {
            LoadRequest* mNext;
            Stats* mStats;
        };
        res::Handle* mHandle;         // 0x08
        res::Handle* mArchiveHandle;  // 0x10
        bool mLoaded;                 // 0x18
        sead::ListNode mListNode;     // 0x20
    };
    KSYS_CHECK_SIZE_NX150(LoadRequest, 0x30);

    StatisticsMgr();
    ~StatisticsMgr();

    void init(sead::Heap* heap);
    Stats* load(sead::Heap* heap, s32 type, const sead::SafeString& name, bool enabled);
    void initStatsDir(const sead::SafeString& map_name);
    void updatePosition(const sead::Vector3f* pos);
    Stats* getStatsPointer(const sead::SafeString& name);
    /// @return non-zero when the query succeeded.
    s32 query(f32* out, s32 mode, Stats* stats, const sead::Vector3f* pos);
    void loadX(Stats* stats, s32 index);

    /// Returns whether the grid statistics for the manager's current position have been loaded.
    bool isGridReady() const { return (mFlags & 0x6) == 0x6; }

    // Not decompiled yet.
    s32 queryImpl(f32* out, s32 mode, Stats* stats, const sead::Vector3f* pos);

private:
    void unloadStats();
    void deleteStats(Stats* stats);
    void changeGrid(s32 grid_x, s32 grid_z);
    void loadStats();

private:
    f32 mPositionX;                               // 0x20
    f32 mPositionZ;                               // 0x24
    s32 mGridX;                                   // 0x28
    s32 mGridZ;                                   // 0x2c
    sead::OffsetList<Stats> mStats;               // 0x30
    sead::PtrArray<Stats> mStatsByName;           // 0x48
    sead::OffsetList<LoadRequest> mLoadRequests;  // 0x58
    LoadRequest* mFreeLoadRequests;               // 0x70
    LoadRequest* mLoadRequestPool;                // 0x78
    s32 mMaxLoadRequests;                         // 0x80
    s32 _84;                                      // 0x84
    sead::CriticalSection mQueryLock;             // 0x88
    u32 mQueryRefCount;                           // 0xc8
    u32 _cc;                                      // 0xcc
    sead::CriticalSection mStatsLock;             // 0xd0
    u32 mFlags;                                   // 0x110
    u32 _114;                                     // 0x114
    sead::SafeString mStatsDir;                   // 0x118
    sead::FixedSafeString<64> mMapName;           // 0x128
};
KSYS_CHECK_SIZE_NX150(StatisticsMgr, 0x180);

}  // namespace ksys
