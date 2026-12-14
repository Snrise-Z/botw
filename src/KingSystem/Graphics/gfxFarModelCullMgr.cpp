#include "KingSystem/Graphics/gfxFarModelCullMgr.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadMemUtil.h>
#include <prim/seadSafeString.h>
#include <resource/seadResource.h>
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/System/StageInfo.h"

// The sead submodule implements Buffer<T>::heapSort with std::make_heap/std::sort_heap, which
// differs from the original game's manual heap sort. Specialize it for Buffer<int> here until
// seadBuffer.h can be edited (lib/sead is a submodule); the specialization is a strong symbol,
// so it overrides the primary template's weak instantiation.
namespace sead {
// NON_MATCHING: the compiler encodes the bounds check and the loop-bound computation differently
// (an extra range check plus a conditional select instead of a conditional increment); the
// algorithm and the sorted result are identical.
template <>
void Buffer<int>::heapSort(s32 start_idx, s32 end_idx) {
    if (start_idx >= mSize || end_idx >= mSize || end_idx - start_idx < 1)
        return;

    u32* const base = reinterpret_cast<u32*>(mBuffer + start_idx);
    const s32 n = end_idx - start_idx + 1;

    // Build the heap.
    for (s32 k = n / 2; k >= 1; --k) {
        const u32 value = base[k - 1];
        s32 child = 2 * k;
        s32 j = k;
        while (child <= n) {
            if (child < n && base[child - 1] < base[child])
                ++child;
            if (base[child - 1] <= value)
                break;
            base[j - 1] = base[child - 1];
            j = child;
            child = 2 * j;
        }
        base[j - 1] = value;
    }

    // Repeatedly move the maximum to the end and restore the heap.
    for (s32 m = n; m >= 2; --m) {
        const u32 value = base[m - 1];
        base[m - 1] = base[0];
        s32 child = 2;
        s32 j = 1;
        while (child < m) {
            if (child < m - 1 && base[child - 1] < base[child])
                ++child;
            if (base[child - 1] <= value)
                break;
            base[j - 1] = base[child - 1];
            j = child;
            child = 2 * j;
        }
        base[j - 1] = value;
    }
}

}  // namespace sead

namespace ksys::gfx {

// Version of the "area" resource that this manager understands.
static constexpr s32 cAreaDataVersion = 2;

// The number of distance states, and the number of secondary entries per state.
static constexpr s32 cNumDistanceStates = 6;
static constexpr s32 cNumEntriesPerState = 4;
static constexpr s32 cNumEntrySlots = cNumDistanceStates * cNumEntriesPerState;

// Actor names (hashes) that are skipped when the current area is a special one.
static constexpr u32 cFilteredHashesLo[] = {0x09b3a7c2, 0xbe03babc};
static constexpr u32 cFilteredHashesHi[] = {0x4fcd25f8, 0x27d04be0};
static constexpr u32 cHashSplitValue = 0x4fcc25f8;

// The maximum size of the area resp. obb resource buffers.
static constexpr u32 cMaxAreaDataSize = 0x96000;
static constexpr u32 cMaxObbDataSize = 0x258000;
/// Classifies how far `dist` is from the culling distance range [min_dist, max_dist].
static s32 calcDistanceState(f32 dist, f32 min_dist, f32 max_dist) {
    if (min_dist < 0.0f || max_dist < 0.0f)
        return 5;

    const f32 d1 = dist - min_dist;
    if (d1 <= 0.0f) {
        const f32 d2 = dist - max_dist;
        if (d2 < 5.0f)
            return 0;

        const bool min_is_far = max_dist + 25.0f < min_dist;
        const f32 extra = min_is_far ? 25.0f : 0.0f;
        const f32 d3 = max_dist + extra + 10.0f;
        if (min_is_far && d2 < 25.0f)
            return 1;
        return d3 < min_dist ? 2 : 3;
    }

    if (d1 <= 100.0f)
        return d1 <= 25.0f ? 3 : 4;

    return 5;
}

FarModelCullMgr::FarModelCullMgr()
    : mReserved(0), mLoadedAreaGrid(-1), mLoadedAreaKey(-1), mLoadedObbIndex(-1), mRoot(nullptr),
      mFlags(0), mSortedCount(0), mAreaCount(0), mAreaIndex(-1), mGridCell(0xffffffff),
      mAreaState(-1), mObbIndex(-1), mObbSubIndex(-1), mParsedAreaIndex(-1), mPrevGridCell(-1),
      mPrevAreaState(-1), mPrevObbIndex(-1), mPrevObbSubIndex(-1), mDistance(0.0f),
      mObbDistMin(-1.0f), mObbDistMax(-1.0f), mLoadedAreaIndex(-1) {}

// NON_MATCHING: the complete object destructor computes the address of the second resource
// handle before clearing the root pointer (register scheduling only).
FarModelCullMgr::~FarModelCullMgr() {
    mAreaData.freeBuffer();
    mObbData.freeBuffer();
    mSortedList.freeBuffer();
    mAreas.freeBuffer();

    delete mRoot;
    mRoot = nullptr;
}

sead::Buffer<int>* FarModelCullMgr::callLoadData(const sead::Vector3f& pos) {
    loadData(pos);

    if (mSortedCount == 0)
        return nullptr;
    return &mSortedList;
}

// NON_MATCHING: register allocation and instruction scheduling differ from the original
// (the resource size bound check is folded into a single comparison, the distance state
// branches are laid out differently, and the area/obb entry loops are emitted with a
// different unrolling); the control flow and the values computed are identical.
void FarModelCullMgr::loadData(const sead::Vector3f& pos) {
    // The graphics system must have been initialized before any data can be loaded.
    if (!System::instance() || !StageInfo::getCurrentMapType().startsWith("MainField") ||
        !(mFlags & 0x400)) {
        mLoadedAreaIndex = -1;
        mPrevObbIndex = -1;
        mPrevObbSubIndex = -1;
        mPrevGridCell = -1;
        mPrevAreaState = -1;
        mObbSubIndex = -1;
        mParsedAreaIndex = -1;
        mAreaState = -1;
        mObbIndex = -1;
        mAreaIndex = -1;
        mGridCell = 0xffffffff;
        mSortedCount = 0;
        mObbDistMin = -1.0f;
        mObbDistMax = -1.0f;
        return;
    }

    // Convert the world position to a coarse grid cell.
    const s32 grid_x = static_cast<s32>(
        sead::Mathf::clamp(static_cast<f32>(sead::Mathf::floor(pos.x / 1000.0f) + 5), 0.0f, 9.0f));
    const s32 grid_z = static_cast<s32>(
        sead::Mathf::clamp(static_cast<f32>(sead::Mathf::floor(pos.z / 1000.0f) + 4), 0.0f, 7.0f));

    mAreaIndex = grid_z * 10 + grid_x;
    mDistance = pos.y;

    mAreaState = calcDistanceState(pos.y, mObbDistMin, mObbDistMax);

    // Position of the coarse grid cell's origin.
    const f32 area_x = static_cast<f32>(grid_x * 1000) - 5000.0f;
    const f32 area_z = static_cast<f32>(grid_z * 1000) - 4000.0f;

    findAreaAndObb(&mObbIndex, &mObbSubIndex, pos);

    bool have_obb = mObbIndex != -1 && mObbSubIndex != -1;

    // Convert the position to a fine grid cell within the area.
    s32 cell_x = sead::Mathf::floor((pos.x - area_x) / 62.5f);
    s32 cell_z = sead::Mathf::floor((pos.z - area_z) / 62.5f);
    if (static_cast<u32>(cell_x) > 14)
        cell_x = 15;
    if (static_cast<u32>(cell_z) > 14)
        cell_z = 15;

    mGridCell = static_cast<u32>(cell_x) | (static_cast<u32>(cell_z) << 4);
    const u32 obb_key =
        ((static_cast<u32>(cell_z) >> 2) & 0x3ffffffe) | (static_cast<u32>(cell_x) >> 3);

    if (mLoadedAreaGrid != mAreaIndex || mLoadedAreaKey != static_cast<s32>(obb_key)) {
        sead::FormatFixedSafeString<256> path;
        path.format("Game/FarModelCullMgr/area/%c%d_%d.fmc", mAreaIndex % 10 + 'A',
                    mAreaIndex / 10 + 1, obb_key);

        res::LoadRequest request;
        request.mRequester = "FarModelCullMgr";

        if (mAreaHandle.load(path, &request)) {
            auto* res = sead::DynamicCast<sead::DirectResource>(mAreaHandle.getResource());
            if (res && res->getRawSize() < cMaxAreaDataSize)
                sead::MemUtil::copy(mAreaData.getBufferPtr(), res->getRawData(), res->getRawSize());
            mAreaHandle.requestUnload();
        }

        mLoadedAreaGrid = mAreaIndex;
        mLoadedAreaKey = static_cast<s32>(obb_key);
    }

    if (have_obb) {
        if (mLoadedObbIndex != mObbIndex) {
            const Area& area = mAreas[mObbIndex];

            sead::FormatFixedSafeString<256> path;
            path.format("Game/FarModelCullMgr/obb/%s_%u.fmc", area.mName.cstr(), area.mId);

            res::LoadRequest request;
            request.mRequester = "FarModelCullMgr";

            if (mObbHandle.load(path, &request)) {
                auto* res = sead::DynamicCast<sead::DirectResource>(mObbHandle.getResource());
                if (res && res->getRawSize() < cMaxObbDataSize)
                    sead::MemUtil::copy(mObbData.getBufferPtr(), res->getRawData(),
                                        res->getRawSize());
                mObbHandle.requestUnload();
            }

            mLoadedObbIndex = mObbIndex;
        }
    }

    // Detect whether the area/obb pair changed since the last update.
    u32 flags = mFlags;
    const bool unchanged = mPrevGridCell == static_cast<s32>(mGridCell) &&
                           mPrevAreaState == mAreaState && mPrevObbIndex == mObbIndex &&
                           mPrevObbSubIndex == mObbSubIndex;
    if (!unchanged) {
        mFlags |= 0x2000;
        flags = mFlags;
    }

    if (flags & 0x1000) {
        if (have_obb) {
            mPrevGridCell = -1;
            mPrevAreaState = -1;
        }
        mPrevObbIndex = mObbIndex;
        mPrevObbSubIndex = mObbSubIndex;
    } else {
        mPrevObbIndex = -1;
        mPrevObbSubIndex = -1;
        mPrevGridCell = static_cast<s32>(mGridCell);
        mPrevAreaState = mAreaState;
        have_obb = false;
    }

    mParsedAreaIndex = mAreaIndex;

    if (!(flags & 0x2000))
        return;

    mSortedCount = 0;
    mObbDistMin = -1.0f;
    mObbDistMax = -1.0f;

    if (have_obb) {
        auto* obb = reinterpret_cast<ObbData*>(mObbData.getBufferPtr());
        const Area& area = mAreas[mLoadedObbIndex];
        if (area.mValue0 != obb->mValue0 || area.mValue1 != obb->mValue1 ||
            area.mCount != obb->mCount)
            return;

        const s32 list_off = obb->mEntries[mObbSubIndex];
        u8* list = list_off == 0 ? nullptr :
                                   reinterpret_cast<u8*>(&obb->mEntries[mObbSubIndex]) + list_off;

        for (s32 i = 0; i < area.mCount; ++i) {
            s32* entry = reinterpret_cast<s32*>(list + i * 4);
            const s32 entry_off = *entry;
            u8* sub = entry_off == 0 ? nullptr : reinterpret_cast<u8*>(entry) + entry_off;
            if (entry_off == 0 || sub == nullptr)
                continue;

            const u32 n = *reinterpret_cast<u32*>(sub);
            if (n == 0)
                continue;

            auto* values = reinterpret_cast<s32*>(sub);
            for (u32 j = 1; j <= n; ++j)
                mSortedList[mSortedCount++] = values[j];
        }
    } else if (flags & 0x800) {
        auto* data = reinterpret_cast<AreaData*>(mAreaData.getBufferPtr());
        if (data->mVersion != cAreaDataVersion)
            return;

        const s32 cell_index = (cell_x & 7) | ((cell_z & 7) << 3);
        auto* base = reinterpret_cast<s32*>(&data->mHashTable[data->mHashTableCount]);
        s32* entry = &base[cell_index];
        const s32 entry_off = *entry;
        u8* p = entry_off == 0 ? nullptr : reinterpret_cast<u8*>(entry) + entry_off;
        if (entry_off == 0 || p == nullptr)
            return;

        auto* pp = reinterpret_cast<s32*>(p);
        const f32 min_dist = *reinterpret_cast<f32*>(&pp[0]);
        const f32 max_dist = *reinterpret_cast<f32*>(&pp[1]);
        mObbDistMin = min_dist;
        mObbDistMax = max_dist;

        u8* sub = pp[2] == 0 ? nullptr : reinterpret_cast<u8*>(&pp[2]) + pp[2];

        mAreaState = calcDistanceState(mDistance, min_dist, max_dist);

        // Some areas cull additional actors in the very last fine cell.
        const bool filter = mAreaIndex == 0x39 && mGridCell == 0xff && mAreaState == 0;

        if (mAreaState <= cNumDistanceStates - 1) {
            auto* table = data->mHashTable;

            for (u32 i = static_cast<u32>(mAreaState) * cNumEntriesPerState; i < cNumEntrySlots;
                 ++i) {
                const s32 off = *reinterpret_cast<s32*>(sub + i * 4);
                u8* list = off == 0 ? nullptr : sub + i * 4 + off;
                if (off == 0 || list == nullptr)
                    continue;

                const u16 n = *reinterpret_cast<u16*>(list);
                if (n == 0)
                    continue;

                for (u32 j = 1; j <= n; ++j) {
                    const u16 index = *reinterpret_cast<u16*>(list + j * 2);
                    const u32 value = table[index];

                    if (filter) {
                        if (value > cHashSplitValue) {
                            if (value == cFilteredHashesHi[0] || value == cFilteredHashesHi[1])
                                continue;
                        } else {
                            if (value == cFilteredHashesLo[0] || value == cFilteredHashesLo[1])
                                continue;
                        }
                    }

                    mSortedList[mSortedCount++] = static_cast<s32>(value);
                }
            }
        }
    }

    if (mSortedCount != 0)
        mSortedList.heapSort(0, mSortedCount - 1);

    mFlags &= ~0x2000;
}

}  // namespace ksys::gfx
