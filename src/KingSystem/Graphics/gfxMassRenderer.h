#pragma once

#include <cfloat>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <heap/seadHeap.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
class ModelDrawObj;
class ModelScene;
}  // namespace gsys

namespace ksys::map {
class PlacementMgr;
class Object;
}  // namespace ksys::map

namespace ksys::gfx {

/// Renders the large groups of identical actors ("mass", e.g. villagers) that
/// PlacementMgr collects for the current area.
class MassRenderer {
    friend class map::PlacementMgr;

public:
    MassRenderer();
    ~MassRenderer();

    struct Config {
        sead::Heap* mHeap;         // 0x00
        sead::Heap* mWorkHeap;     // 0x08
        gsys::ModelScene* mScene;  // 0x10
        s32 mMaxInstances;         // 0x18
        s32 mNumInstances;         // 0x1c
        f32 mFadeDuration;         // 0x20
        bool mEnabled;             // 0x24
    };

    enum class Flags : u32 {
        /// Set while the mass renderer's fade value is greater than 0 (it is fading out).
        Fading = 0x4,
    };

    /// Clears the fade flag, e.g. when the mass renderer is restored after a reset.
    void clearFading() { mFlags &= ~static_cast<u32>(Flags::Fading); }

    /// Initialises the renderer: allocates the group pool, creates and binds the three models and
    /// sets up the work heap if the config provides one.
    void init(const Config& config);
    /// Creates the work heap and allocates the draw objects and the per-slot buffers.
    void createWorkHeap(sead::Heap* heap);

    /// Prepares a new draw buffer for the objects that were traversed for the current area.
    void setup(const sead::PtrArray<map::Object>& objects, const sead::Vector3f& camera_pos,
               f32 fade);
    /// Binds the prepared draw buffer and returns whether anything should be drawn.
    bool update(map::PlacementMgr* mgr);
    void requestDraw(map::PlacementMgr* mgr, bool flag);

    /// Resets the slot release state and frees the object buffer (first step of the teardown).
    void beginRelease();
    /// Destroys one slot's model per call; returns true once all slots have been destroyed.
    bool releaseNextSlot();

private:
    /// Per-instance data for one draw object.
    struct Instance {
        gsys::ModelDrawObj* mDrawObj;  // 0x00
        u64 _8;                        // 0x08
    };
    KSYS_CHECK_SIZE_NX150(Instance, 0x10);

    /// Per-instance transform data.
    struct DrawData {
        u16 mValue0;   // 0x00
        u16 mValue1;   // 0x02
        u8 _04[0x14];  // 0x04
    };
    KSYS_CHECK_SIZE_NX150(DrawData, 0x18);

    /// A single set of models and per-instance data. Three of these are used in rotation so the
    /// game never renders a buffer that is currently being rebuilt.
    struct Slot {
        sead::Vector3f mCameraPos;                                   // 0x00
        f32 mFade = 0.0f;                                            // 0x0c
        gsys::Model* mModel = nullptr;                               // 0x10
        sead::Buffer<Instance> mInstances;                           // 0x18
        sead::Buffer<gsys::ModelDrawObj*> mIndices;                  // 0x28
        sead::Buffer<DrawData> mData;                                // 0x38
        sead::Buffer<u32> mBitmask;                                  // 0x48
        sead::Vector4f mBBox{FLT_MAX, FLT_MAX, -FLT_MAX, -FLT_MAX};  // 0x58
        u32 mFlags = 0;                                              // 0x68
        u32 _6c = 0;                                                 // 0x6c
    };
    KSYS_CHECK_SIZE_NX150(Slot, 0x70);

    /// A group of objects that share the same actor data entry.
    union Group {
        Group* next;  // 0x00 (only used while the node is on the free list)
        struct {
            u16 mActorDataIdx;  // 0x00
            u16 mStart;         // 0x02
            u16 mEnd;           // 0x04
            bool mProcessed;    // 0x06
            u8 _07;             // 0x07
        };
    };
    KSYS_CHECK_SIZE_NX150(Group, 0x08);

    /// Pools the group nodes together with the array of active groups.
    struct GroupPool {
        sead::PtrArray<Group> mGroups;  // 0x00
        Group* mFree = nullptr;         // 0x10
        Group* mWork = nullptr;         // 0x18
    };
    KSYS_CHECK_SIZE_NX150(GroupPool, 0x20);

    void dispose(bool free_buffers);

    /// Called by update() for every active group; builds the instance data of @a group in @a slot.
    void buildInstances(s32 slot, map::PlacementMgr* mgr, Group* group);
    /// Called by requestDraw(); swaps the draw buffers around.
    void updateDrawBuffers();
    /// Heap-sorts mObjects. (Implemented together with MassRenderer at 0x71011e4224.)
    void sortObjects(s32 (*&cmp)(const void* a, const void* b));

    void addGroup(u16 actor_data_idx, u16 start, u16 end);

    sead::PtrArray<map::Object> mObjects;          // 0x00
    u32 _10 = 0;                                   // 0x10
    GroupPool mGroupPool;                          // 0x18
    sead::CriticalSection mCS;                     // 0x38
    s32 mDrawIndex = 0;                            // 0x78
    s32 mNextIndex = 0;                            // 0x7c
    u32 _80 = 0;                                   // 0x80
    gsys::ModelScene* mScene = nullptr;            // 0x88
    s32 mNumInstances = 0;                         // 0x90
    s32 mMaxInstances = 0;                         // 0x94
    f32 mFadeDuration = 0.2f;                      // 0x98
    sead::Heap* mWorkHeap = nullptr;               // 0xa0
    s32 mNumModelDrawObjs = 0;                     // 0xa8
    gsys::ModelDrawObj* mModelDrawObjs = nullptr;  // 0xb0
    Slot mSlots[3];                                // 0xb8
    s32 mSlotState = -1;                           // 0x208
    u32 _20c = 0;                                  // 0x20c
    sead::CriticalSection mCS2;                    // 0x210
    u32 mFlags = 0;                                // 0x250
    u32 _254 = 0;                                  // 0x254
};
KSYS_CHECK_SIZE_NX150(MassRenderer, 0x258);

}  // namespace ksys::gfx
