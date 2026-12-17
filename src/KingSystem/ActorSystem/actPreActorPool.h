#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::map {
class Object;
class PlacementMap;
class PlacementTree;
}  // namespace ksys::map

namespace ksys::act {

/// Holds the pools of pre-placed map objects, split into one pool per "group".
class PreActorPool {
public:
    PreActorPool(sead::Heap* heap, s32 num_objs);
    ~PreActorPool();

    // TODO: these are the original PlacementObjs functions (freeObjects is 0x7101256cc4);
    // PreActorPool is presumably derived from a PlacementObjs base class that does not exist in
    // the repo yet. Remove this declaration once that base class is introduced.
    // TODO: the following ones are only declared, not decompiled yet; their function-list rows
    // have no symbol name yet, so calls to them are checked as wildcards.
    /// Frees every in-use object of every group.
    void freeObjects();
    /// Returns the next unused object of the given group and marks it as in use, or null if that
    /// group's pool is full.
    map::Object* allocObj(s32 group_idx);
    /// Adds every in-use object that requests a static compound instance to @a tree.
    void addObjsToTree(map::PlacementTree* tree);
    /// Binary-searches a group for the object whose hash id is @a hash. Group 0 is searched in
    /// [@a start_idx, @a end_idx); every other group is searched in full. Returns null if there
    /// is no such object.
    map::Object* findObjByHash(u32* hash, int group_idx, int start_idx, int end_idx);
    /// Same as findObjByHash, but searches every group. The group the object was found in, if
    /// any, is written to @a out_group.
    map::Object* findObjByHashInAllGroups(u32* hash, int start_idx, int end_idx, int* out_group);
    /// Assigns @a pmap to the first dynamic group (groups 1 to 9; group 0 is the main group) that
    /// does not have a placement map yet and returns its index, or -1 if all of them have one.
    s32 allocGroupForDynamicMap(map::PlacementMap* pmap);
    /// Clears the group's placement map and marks all of its objects as unused.
    void resetGroup(s32 group_idx);

    struct Group {
        s32 mCapacity;            // 0x00
        map::Object* mObjects;    // 0x08
        s32 mNumInUse;            // 0x10
        map::PlacementMap* mMap;  // 0x18
    };
    KSYS_CHECK_SIZE_NX150(Group, 0x20);

    /// Returns the group for @a group_idx; out-of-range indices fall back to group 0.
    Group& getGroup(int group_idx) {
        const int idx = static_cast<u32>(group_idx) < 10 ? group_idx : 0;
        return mGroups[idx];
    }

private:
    void initGroup(Group& g, s32 capacity, sead::Heap* heap);

    u8 _0[0x8];         // 0x00, not touched by the decompiled code yet
    Group mGroups[10];  // 0x08
    sead::Heap* mHeap;  // 0x148
};
KSYS_CHECK_SIZE_NX150(PreActorPool, 0x150);

}  // namespace ksys::act
