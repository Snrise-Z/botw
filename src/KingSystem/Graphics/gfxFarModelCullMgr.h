#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// Manages the far model culling data for the current area.
class FarModelCullMgr : public sead::hostio::Node {
public:
    FarModelCullMgr();
    virtual ~FarModelCullMgr();

    /// Loads the far model culling data for the given position.
    /// @return the sorted model list, or nullptr if there is nothing to draw.
    sead::Buffer<int>* callLoadData(const sead::Vector3f& pos);

    /// Returns the number of entries in the sorted model list produced by callLoadData.
    s32 getSortedCount() const { return mSortedCount; }

    void loadData(const sead::Vector3f& pos);

private:
    /// One entry of the "area" resource: an actor that is culled by distance.
    struct Area {
        sead::Vector3f mPos;              // 0x00
        sead::Vector3f mSize;             // 0x0c
        sead::Quatf mRotation;            // 0x18
        sead::FixedSafeString<16> mName;  // 0x28
        s32 mValue0;                      // 0x50
        s32 mValue1;                      // 0x54
        u32 mId;                          // 0x58
        s32 mCount;                       // 0x5c
    };
    KSYS_CHECK_SIZE_NX150(Area, 0x60);

    /// Finds the area and obb entry that the given position belongs to.
    void findAreaAndObb(s32* out_area, s32* out_obb, const sead::Vector3f& pos);

    /// Header of the "area" resource. The hash table holds `mHashTableCount` entries and is
    /// immediately followed by the entry table.
    struct AreaData {
        u32 mVersion;         // 0x00
        u32 mHashTableCount;  // 0x04
        u32 mHashTable[];     // 0x08
    };

    /// Header of the "obb" resource. `mEntries` holds `mCount` self-relative offsets.
    struct ObbData {
        s32 mValue0;     // 0x00
        s32 mValue1;     // 0x04
        s32 mCount;      // 0x08
        s32 mEntries[];  // 0x0c
    };

    sead::Buffer<Area> mAreas;      // 0x08
    sead::Buffer<int> mSortedList;  // 0x18
    // The two following buffers are only default-constructed (and never resized or read by the
    // decompiled functions); their element type is unknown.
    sead::Buffer<u8> _28;        // 0x28
    sead::Buffer<u8> _38;        // 0x38
    res::Handle mAreaHandle;     // 0x48
    u64 mReserved;               // 0x98 (zero-initialised, not read by any decompiled function)
    sead::Buffer<u8> mAreaData;  // 0xa0
    s32 mLoadedAreaGrid;         // 0xb0
    s32 mLoadedAreaKey;          // 0xb4
    res::Handle mObbHandle;      // 0xb8
    sead::Buffer<u8> mObbData;   // 0x108
    s32 mLoadedObbIndex;         // 0x118
    // The object pointed to by mRoot is not a FarModelCullMgr: the functions called through it
    // (unregisterModelUnit..., etc.) use a flag at offset 0x638. It is never assigned by the
    // decompiled functions, so its type cannot be determined yet.
    FarModelCullMgr* mRoot;  // 0x120
    u32 mFlags;              // 0x128
    s32 mSortedCount;        // 0x12c
    s32 mAreaCount;          // 0x130
    s32 mAreaIndex;          // 0x134
    u32 mGridCell;           // 0x138
    s32 mAreaState;          // 0x13c
    s32 mObbIndex;           // 0x140
    s32 mObbSubIndex;        // 0x144
    s32 mParsedAreaIndex;    // 0x148
    s32 mPrevGridCell;       // 0x14c
    s32 mPrevAreaState;      // 0x150
    s32 mPrevObbIndex;       // 0x154
    s32 mPrevObbSubIndex;    // 0x158
    f32 mDistance;           // 0x15c
    f32 mObbDistMin;         // 0x160
    f32 mObbDistMax;         // 0x164
    s32 mLoadedAreaIndex;    // 0x168
    u8 _16c[0xc];            // 0x16c (not touched by any decompiled function)
};

KSYS_CHECK_SIZE_NX150(FarModelCullMgr, 0x178);

}  // namespace ksys::gfx
