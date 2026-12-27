#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

/// Loads the .hknm2 navigation meshes used by the Havok AI system.
class NavMeshLoadMgr {
public:
    NavMeshLoadMgr();
    virtual ~NavMeshLoadMgr();

    void load(sead::Heap* heap, const sead::SafeString& path);
    void unload();

    /// Applies @a mtx to the nav mesh instance at @a index used for a field body group.
    void updateNavMeshInstance(s32 index, const sead::Matrix34f& mtx);

    /// Loads the nav meshes of the grid cells that surround @a pos and unloads the ones that are
    /// no longer needed.
    void loadAroundPosition(const sead::Vector3f& pos);

    /// Whether the nav mesh covering @a pos is loaded and ready for path searches.
    bool isReadyAt(const sead::Vector3f& pos);

private:
    /// A single nav mesh resource together with the state NavMeshLoadMgr tracks for it.
    struct Entry {
        res::Handle mHandle;  // 0x00
        s32 mGridX = -1;      // 0x50
        s32 mGridZ = -1;      // 0x54
        u8 mLoadState = 0;    // 0x58
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x60);

    u32 mNumEntries = 0;               // 0x08
    Entry* mEntries = nullptr;         // 0x10
    sead::FixedSafeString<256> mPath;  // 0x18
    sead::CriticalSection mCS;         // 0x130
    s32 mOriginX = 0;                  // 0x170
    s32 mOriginZ = 0;                  // 0x174
    s32 mCellSizeX = 0;                // 0x178
    s32 mCellSizeZ = 0;                // 0x17c
    s32 mGridSizeX = 0;                // 0x180
    s32 mGridSizeZ = 0;                // 0x184
    s32 mGridIndexX = -1;              // 0x188
    s32 mGridIndexZ = -1;              // 0x18c
    bool mDisabled = false;            // 0x190
};
KSYS_CHECK_SIZE_NX150(NavMeshLoadMgr, 0x198);

}  // namespace ksys::phys
