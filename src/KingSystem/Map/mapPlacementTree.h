#pragma once

#include <container/seadBuffer.h>
#include <container/seadObjArray.h>
#include <limits>
#include <math/seadVector.h>
#include <thread/seadReadWriteLock.h>
#include "KingSystem/Map/mapPlacementMgr.h"

using F32Limits = std::numeric_limits<f32>;

namespace ksys::map {

class Object;

/// Counts of the placement objects that checkSpawnStuff added to the traverse result arrays.
/// Callers ignore the result; it only has to have the right size and passing convention.
struct SpawnStats {
    s32 mCounts[6];
};
KSYS_CHECK_SIZE_NX150(SpawnStats, 0x18);

// FIXME
class PlacementTree {
    struct TreeObject {
        u32 _0;
        u32 _4;
        u32 _8;
        f32 _c;
        f32 _10;
        f32 _14;
    };

public:
    PlacementTree();
    ~PlacementTree();

    void resetPlacementObjPtrs();
    /// Adds @a obj to the tree's placement cells.
    void calledForPlaceActor1(Object* obj);

    /// Returns the index of the placement tree cell that contains @a pos, starting the search
    /// at cell @a start.
    s32 calcIndexFromPosition(const sead::Vector3f& pos, s32 start) const;

    /// Adds the placement objects around @a pos to the traverse result arrays of @a results,
    /// filtered with @a traverse_flags. @a mode and @a index are passed through to the traversal
    /// helpers.
    SpawnStats checkSpawnStuff(s32 mode, PlacementMgr::TraverseResults* results, PlacementMgr* mgr,
                               s32 tree_index, s32 traverse_flags, const sead::Vector3f* pos,
                               sead::Buffer<int>* load_data, f32 dist, s32 far_field, s32 index);

    sead::Buffer<TreeObject> mBuffer{};
    sead::Buffer<u32*> mObjects{};
    void* _20{};
    /// Heap array of placement object pointers released by the destructor; resetPlacementObjPtrs
    /// turns it into a free list threaded through the slots.
    Object** mPlacementObjPtrs{};
    u32 _30{};
    f32 _34 = F32Limits::max();
    f32 _38 = F32Limits::max();
    f32 _3c = F32Limits::lowest();
    f32 _40 = F32Limits::lowest();
    sead::ReadWriteLock mLock{};
};

}  // namespace ksys::map
