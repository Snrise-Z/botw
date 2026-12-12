#include "KingSystem/System/StatisticsMgr.h"

#include <algorithm>

#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"

namespace {

/// Grid offsets for the four sub-regions covered by one statistics type.
const s32 sGridOffsets[4][2] = {{0, 0}, {1, 0}, {0, 1}, {1, 1}};

struct StatType {
    const char* mName;         // 0x00
    const char* mSubName;      // 0x08
    const char* mDisplayName;  // 0x10
    bool mEnabled;             // 0x18
    u64 mId;                   // 0x20
};

const StatType sStatTypes[] = {
    {"forest_density", "", "森林密度", true, 0x1},
    {"forest_type", "", "森林種類", true, 0x2},
    {"water_depth", "", "水の深度", true, 0x3},
    {"water_flow", "", "水の流速", true, 0x4},
    {"water_gradient", "", "水面の傾き", true, 0x5},
    {"water_distance", "", "水辺までの距離", true, 0x6},
    {"route_distance", "", "街道までの距離", true, 0x7},
    {"terrain_embedded_edge", "", "テラインへの埋没情報", true, 0x8},
    {"terrain_is_in_door", "", "テラインへのInDoor情報", true, 0x9},
    {"terrain_hidden", "", "テラインへの不可視情報", true, 0xa},
    {"material_map", "", "マテリアルの分布情報", true, 0xb},
    {"solar_irradiation", "", "日照割合", false, 0xc},
    {"player_safety_restart", "", "プレイヤ安全復帰", true, 0xd},
    {"rock_distribution", "", "岩の分布情報", true, 0xe},
    {"autoplacement_forbid", "", "わきだし禁止", true, 0x0},
};
constexpr s32 cNumStatTypes = static_cast<s32>(sizeof(sStatTypes) / sizeof(sStatTypes[0]));

/// Sift-down step of the manual heap sort; kept inline so it matches the original inlined sort.
__attribute__((always_inline)) inline void siftDownStats(ksys::StatisticsMgr::Stats** array,
                                                         s32 root, s32 size) {
    ksys::StatisticsMgr::Stats* value = array[root];
    while (root * 2 + 1 < size) {
        s32 child = root * 2 + 1;
        if (child + 1 < size && array[child]->mName < array[child + 1]->mName)
            ++child;
        if (!(value->mName < array[child]->mName))
            break;
        array[root] = array[child];
        root = child;
    }
    array[root] = value;
}

}  // namespace

namespace ksys {

// NON_MATCHING: the constructor's member zeroing is coalesced into a memset and the
// lock/pool fields are scheduled differently; the logic is identical.
SEAD_SINGLETON_DISPOSER_IMPL(StatisticsMgr)

StatisticsMgr::StatisticsMgr() {
    mPositionX = 0.0f;
    mPositionZ = 0.0f;
    mGridX = 0;
    mGridZ = 0;
    mStats.initOffset(0);
    mLoadRequests.initOffset(offsetof(LoadRequest, mListNode));
    mFreeLoadRequests = nullptr;
    mLoadRequestPool = nullptr;
    mMaxLoadRequests = 0;
    _84 = 0;
    mQueryRefCount = 0;
    _cc = 0;
    mFlags = 0;
    mMapName.clear();
}

// NON_MATCHING: identical cleanup; the in-flight request free-list rebuild uses a
// different instruction schedule.
StatisticsMgr::~StatisticsMgr() {
    unloadStats();

    while (!mStats.isEmpty()) {
        Stats* stats = mStats.front();
        mStats.popFront();
        deleteStats(stats);
    }

    mStatsByName.freeBuffer();

    if (mLoadRequestPool) {
        // Return all in-flight request nodes to the free list before releasing the pool.
        while (!mLoadRequests.isEmpty()) {
            LoadRequest* request = mLoadRequests.front();
            mLoadRequests.popFront();
            request->mNext = mFreeLoadRequests;
            mFreeLoadRequests = request;
        }
        operator delete[](mLoadRequestPool);
        mLoadRequestPool = nullptr;
        mFreeLoadRequests = nullptr;
        mMaxLoadRequests = 0;
    }
}

// NON_MATCHING: identical logic; the inline heap sift-down is expressed as an equivalent
// root/child walk and is scheduled differently (16 bytes larger).
void StatisticsMgr::init(sead::Heap* heap) {
    for (s32 i = 0; i < cNumStatTypes; ++i) {
        Stats* stats = load(heap, i, sStatTypes[i].mName, i != 11);
        mStats.pushBack(stats);
    }

    mPositionX = 0.0f;
    mPositionZ = 0.0f;
    mGridX = 0xffff;
    mGridZ = 0xffff;

    const s32 num_stats = mStats.size();
    if (num_stats != 0) {
        mStatsByName.allocBuffer(num_stats, heap, 8);

        Stats* stats = nullptr;
        mStatsByName.clear();
        for (s32 i = 0; i < num_stats; ++i) {
            stats = mStats.nth(i);
            if (mStatsByName.size() < mStatsByName.capacity())
                mStatsByName.pushBack(stats);
        }

        const s32 num_requests = num_stats * 4;
        LoadRequest* pool = new (heap, 8, std::nothrow) LoadRequest[num_requests];
        if (pool) {
            for (s32 i = 0; i < num_requests - 1; ++i)
                pool[i].mNext = &pool[i + 1];
            pool[num_requests - 1].mNext = nullptr;

            mLoadRequestPool = pool;
            mFreeLoadRequests = pool;
            mMaxLoadRequests = num_requests;
        }

        // Sort the statistics by name so getStatsPointer can binary search them.
        const s32 size = mStatsByName.size();
        if (size >= 2) {
            Stats** array = mStatsByName.data();
            for (s32 start = size / 2; start > 0;) {
                --start;
                siftDownStats(array, start, size);
            }
            for (s32 end = size; end > 1;) {
                --end;
                std::swap(array[0], array[end]);
                siftDownStats(array, 0, end);
            }
        }
    }

    mFlags = (mFlags & ~0xd) | 0x9;
}

StatisticsMgr::Stats* StatisticsMgr::load(sead::Heap* heap, s32 type, const sead::SafeString& name,
                                          bool enabled) {
    Stats* stats = new (heap) Stats;
    stats->mName = name;
    stats->mType = static_cast<u8>(type);
    stats->mIsAoc = enabled;
    stats->mEnabled = enabled;

    stats->mBoxes[0] = nullptr;
    stats->mBoxes[1] = nullptr;
    stats->mBoxes[2] = nullptr;
    stats->mBoxes[3] = nullptr;

    for (s32 i = 0; i < 4; ++i) {
        stats->mStatsHandles[i] = new (heap) res::Handle;
        stats->mAgstatsHandles[i] = new (heap) res::Handle;
    }

    return stats;
}

void StatisticsMgr::initStatsDir(const sead::SafeString& map_name) {
    mMapName = map_name;

    if (mMapName == sead::SafeString("MainField")) {
        mStatsDir = sead::SafeString("Game/Stats");
        mFlags |= 0x4u;
    } else if (mMapName == sead::SafeString("AocField")) {
        mStatsDir = sead::SafeString("Game/AocField/Stats");
        mFlags |= 0x4u;
    } else {
        mStatsDir = sead::SafeString("Game/Stats");
        mFlags &= ~0x4u;
    }
}

// NON_MATCHING: identical logic; the grid clamp selects the bounds with an equivalent
// branchless form and a different condition direction.
void StatisticsMgr::updatePosition(const sead::Vector3f* pos) {
    if (!(mFlags & 0x1))
        return;

    if (!pos || (mFlags & 0x6) != 0x6) {
        if (mGridX != 0xffff || mGridZ != 0xffff)
            unloadStats();
    } else {
        mPositionX = pos->x;
        mPositionZ = pos->z;

        s32 grid_x = static_cast<s32>((pos->x - 250.0f) / 500.0f + 10.0f);
        if (grid_x > 18)
            grid_x = 18;
        if (grid_x < 0)
            grid_x = 0;

        s32 grid_z = static_cast<s32>((pos->z - 250.0f) / 500.0f + 8.0f);
        if (grid_z > 14)
            grid_z = 14;
        if (grid_z < 0)
            grid_z = 0;

        if (mGridX != grid_x || mGridZ != grid_z)
            changeGrid(grid_x, grid_z);
    }

    if (mLoadRequests.size() != 0)
        loadStats();
}

// NON_MATCHING: identical binary search; the name comparison normalises the byte
// difference to a sign with an equivalent shift form.
StatisticsMgr::Stats* StatisticsMgr::getStatsPointer(const sead::SafeString& name) {
    const s32 num = mStatsByName.size();
    if (num == 0)
        return nullptr;

    s32 low = 0;
    s32 high = num - 1;
    while (low < high) {
        const s32 mid = (low + high) / 2;
        if (mStatsByName[mid]->mName.compare(name) < 0)
            low = mid + 1;
        else
            high = mid;
    }

    Stats* stats = mStatsByName[low];
    if (stats->mName == name)
        return stats;
    return nullptr;
}

bool StatisticsMgr::query(f32* out, s32 mode, Stats* stats, const sead::Vector3f* pos) {
    return queryImpl(out, mode, stats, pos);
}

// NON_MATCHING: identical logic; the FormatFixedSafeString temporaries and the load
// request node initialisation are scheduled in an equivalent but different order.
void StatisticsMgr::loadX(Stats* stats, s32 index) {
    const s32 grid_x = mGridX + sGridOffsets[index][0];
    const s32 grid_z = mGridZ + sGridOffsets[index][1];

    if (!(mFlags & 0x8) || stats->mType == 11) {
        sead::FixedSafeString<16> grid_name;
        grid_name.format("%c-%d.%d%d", static_cast<char>('A' + (grid_x >> 1)), (grid_z >> 1) + 1,
                         grid_x & 1, grid_z & 1);

        sead::FixedSafeString<128> name;
        name.format("%s/%s.%s.agstats", stats->mName.cstr(), grid_name.cstr(), stats->mName.cstr());

        res::Handle* handle = stats->mAgstatsHandles[index];
        sead::FormatFixedSafeString<256> path("%s/%s", mStatsDir.cstr(), name.cstr());
        handle->requestLoad(path, nullptr, nullptr);

        LoadRequest* request = nullptr;
        if (mLoadRequests.size() < mMaxLoadRequests) {
            request = mFreeLoadRequests;
            if (request)
                mFreeLoadRequests = request->mNext;
            request->mNext = nullptr;
            request->mHandle = nullptr;
            request->mArchiveHandle = nullptr;
            request->mLoaded = false;
            mLoadRequests.pushBack(request);
        }
        request->mStats = stats;
        request->mHandle = handle;
        request->mArchiveHandle = nullptr;
        request->mLoaded = false;
    } else {
        sead::FixedSafeString<16> grid_name;
        grid_name.format("%c-%d.%d%d", static_cast<char>('A' + (grid_x >> 1)), (grid_z >> 1) + 1,
                         grid_x & 1, grid_z & 1);

        res::LoadRequest request;
        sead::FormatFixedSafeString<256> path("%s/archive/%s.stats", mStatsDir.cstr(),
                                              grid_name.cstr());
        if (aoc::Manager* mgr = aoc::Manager::instance())
            request.mAocFileDevice = mgr->getFileDeviceForGame(path);

        res::Handle* handle = stats->mStatsHandles[index];
        handle->requestLoad(path, &request, nullptr);

        LoadRequest* node = nullptr;
        if (mLoadRequests.size() < mMaxLoadRequests) {
            node = mFreeLoadRequests;
            if (node)
                mFreeLoadRequests = node->mNext;
            node->mNext = nullptr;
            node->mHandle = nullptr;
            node->mArchiveHandle = nullptr;
            node->mLoaded = false;
            mLoadRequests.pushBack(node);
        }
        node->mStats = stats;
        node->mHandle = stats->mAgstatsHandles[index];
        node->mArchiveHandle = handle;
        node->mLoaded = handle != nullptr;
    }
}

}  // namespace ksys
