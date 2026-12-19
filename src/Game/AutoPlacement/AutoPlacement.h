#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RayCastForRequest;
class RigidBody;
}  // namespace ksys::phys

namespace uking {

class AutoPlacement;
struct AutoPlacementFlowRes;
class PlacementThing;

struct PlacementGroup {
    /// Name of the map unit this group spawns.
    sead::SafeString mUnitName;  // 0x00
    /// Search radius used to decide whether the group is near a placement request.
    f32 mGroupRadius;  // 0x10
    /// Vertical offset applied to the spawn position.
    f32 mOffsetPosY;  // 0x14
    /// Grid cell this group was created in.
    u8 mCellX;  // 0x18
    u8 mCellY;  // 0x19
    /// Number of actors to spawn from this group.
    u8 mSpawnCount;  // 0x1a
    /// Number of actors in this group that are spawned holding a weapon.
    u8 mEquipWeaponActorCount;  // 0x1b
    /// Placement type reported by the flow resource.
    u8 mPlacementType;  // 0x1c
    /// Spawn locator type; 0xff if the group has no locator.
    u8 mSpawnType;  // 0x1d
    /// Set while the group is being filled in; cleared by reset().
    u8 mActive;  // 0x1e
    /// Spawn options: bit 0 = random near flag, bit 1 = mimicry, bit 2 = spawn in the air.
    u8 mFlags;  // 0x1f
    /// Index into AutoPlacement::mObjectRefs, or -1 if unused.
    s16 mObjectRefIndex;  // 0x20
    /// Locator index reported by the flow, or -1 if unused.
    u16 mSpawnLocatorIdx;  // 0x22
    /// Number of held actors that died before they could be released.
    u8 mNumDead;  // 0x24
    /// Additional flow output copied into the group, or 0xff if unused.
    u8 mSpawnUnitIdx;  // 0x25
    /// Item-use index picked for the group, or -1 if unused.
    s8 mItemUseIdx;  // 0x26
    /// Position the group is spawned at.
    sead::Vector3f mPosition;  // 0x28
    /// Transform of the spawn locator.
    sead::Matrix34f mMatrix;  // 0x34
    /// The "RideList" actor name associated with this group.
    sead::SafeString mRideList;  // 0x68
    /// Route distance to the nearest spawn point, plus 100.
    f32 mTraverseDistPlus100;  // 0x78
    /// Route distance to the nearest spawn point.
    f32 mTraverseDist;  // 0x7c
    /// Number of actors currently spawned from this group.
    sead::Atomic<u32> mNumSpawned{};  // 0x80
};
KSYS_CHECK_SIZE_NX150(PlacementGroup, 0x88);

class PlacementThing {
public:
    enum class State : u32 {
        Invalid,
        Uninitialized,
        Initialized,
        LayersDone,
        RaycastDone,
        PlacementDone,
    };

    explicit PlacementThing(bool sweep_search)
        : mDelegate{this, &PlacementThing::onRaycastHit}, mbSweepSearch(sweep_search) {}

    bool invoke();
    bool stepGroundAndWaterRay();
    void stepRaycast();
    /// Raycast callback; records whether the ray hit a tree or an AirWallHorse.
    void onRaycastHit(ksys::phys::RigidBody*);
    const char* getCurrentGroundMat() const;
    const char* getCurrentWaterSubMat() const;
    /// Normal of the surface hit by the last raycast.
    const sead::Vector3f& getHitNormal() const { return mHitNormal; }
    /// Ground position found by the raycast; used as the position of placement queries.
    const sead::Vector3f& getQueryVec() const { return mQueryVec; }
    /// Height of the water surface relative to the ground position, or -1 if no water was hit.
    f32 getWaterQuery() const { return mWaterQuery; }
    /// Records whether the ground position ended up under water.
    void setUnderwater(bool underwater) { mUnderwater = underwater; }

private:
    friend class AutoPlacement;

    ksys::phys::RayCastForRequest* mRaycast{};
    /// Whether the raycast found a valid position.
    u8 mbHit{};
    u8 mUnderwater{};
    /// Whether the raycast hit a tree or an actor that forbids auto placement.
    u8 mHitTree{};
    /// Whether the raycast hit an AirWallHorse.
    u8 mHitAirWallHorse{};
    sead::Vector3f mVec1{};
    sead::Vector3f mQueryVec{};
    sead::Vector3f mHitNormal{0.0f, 1.0f, 0.0f};
    ksys::phys::MaterialMask mMask1;
    ksys::phys::MaterialMask mMask2;
    f32 mWaterQuery = -1.0f;
    sead::Delegate1<PlacementThing, ksys::phys::RigidBody*> mDelegate;
    sead::CriticalSection mCS{};
    State mState;
    /// Whether to sweep raycasts in a circle instead of casting a single vertical ray.
    u8 mbSweepSearch{};
    /// Current step of the radial sweep (0..8).
    s8 mSweepStep{};
};

struct ActorSpawnInfo {
    enum class SpawnLocation : u16 {
        CheckBirdSafetyArea = 1,

        // exclusive
        TrunkOrGlowStoneLocator = 2,
        CreateFromTrunkLocator = 4,
        TrunkLocatorRandom = 8,
        CreateFromBranchLocator = 0x10,
        BranchLocatorRandom = 0x20,
        OnTreeLocator = 0x40,
        OnTreeLocatorRandom = 0x80,

        IsSnowBall = 0x100,
    };

    void calcSpawnLocations();

    sead::SafeString name{};
    AutoPlacementFlowRes* flow;
    /// Maximum number of actors to spawn for this entry.
    u8 mMaxSpawns;
    /// Number of actors already spawned for this entry.
    u8 mNumSpawned;
    sead::TypedBitFlag<SpawnLocation> spawn_location{};
    /// Maximum number of spawn attempts for this entry.
    u16 mMaxAttempts;
    /// Number of spawn attempts made so far.
    u16 mNumAttempts;
};

/// Returns whether @a group is allowed to spawn its actors for the given @a distance.
/// When @a check_life_conditions is set, the time and weather conditions of the actor are tested
/// as well.
bool canSpawnAutoPlacementEntry(AutoPlacement* placement, PlacementGroup* group, f32 distance,
                                bool check_life_conditions);

class AutoPlacement {
public:
    AutoPlacement();
    ~AutoPlacement();

    /// Sets the near flag and allocates the spawn info and object reference buffers.
    bool init(sead::Heap* heap, u8 near_flag, s32 max_spawn_infos, s32 max_object_refs);
    /// Returns whether this placement's grid cell is the same as or adjacent to the given cell.
    u32 isCellNear(u32 cell_x, u32 cell_y);
    void reset(bool force);

    bool hasNearbyPlacedActorWithNameInGroup(const sead::SafeString& name,
                                             const sead::Vector3f& pos, f32& distance);

    /// Finds the spawnable group nearest to @a pos and writes its position to @a out_pos.
    PlacementGroup* findNearestSpawnableEntry(sead::Vector3f* out_pos, f32* out_distance,
                                              const sead::SafeString& name,
                                              const sead::Vector3f& pos);

    void setSpawnInfo(const sead::SafeString& name, s32 count);
    void buildSpawnInfoList(u8 a, u8 b, bool c);
    /// Discards the spawn info so that no entry is spawned until it is set again.
    void clearSpawnInfo();
    void collectNearbyPlacementLocators(sead::PtrArrayImpl* arrays, const sead::Vector3f& pos);

    /// Advances the spawn state and returns whether the current group can spawn its actors.
    bool stepSpawnState();
    /// Returns the next group that is active and still has spawns left, or -1 if there is none.
    s32 selectNextSpawnableGroup(const sead::Vector3f& pos);
    bool stepRandomPosRaycast(const sead::Vector3f* pos);
    void startFlowForNextEntry();
    /// Records a spawn request for the current flow entry in a new group.
    void addSpawnRequest(AutoPlacementFlowRes* res, s32 spawn_count, s32 equip_weapon_count,
                         const sead::SafeString& ride_list, bool mimicry, f32 group_radius,
                         f32 offset_pos_y);
    /// Returns whether the current group matches a spawn request with the given parameters.
    bool doesCurrentEntryMatchRequest(const sead::SafeString& name, s32 min_count, s32 max_count,
                                      s32 placement_type, bool mimicry);
    /// Finds the spawn transform of @a unit_name for the given locator type. Writes the transform
    /// to @a mtx and the matching object reference index to @a object_ref_idx.
    bool findLocatorSpawnTransform(const sead::SafeString& unit_name, sead::Matrix34f* mtx,
                                   s32* object_ref_idx, s32 spawn_type, s32 idx);

    /// Returns whether the eco area item set of @a placement_type at @a pos contains a spawnable
    /// entry named @a name. Nearby placements always pass.
    bool isAreaItemAvailable(const sead::SafeString& name, u32 placement_type,
                             const sead::Vector3f& pos);
    /// Returns whether the actor of @a info is allowed to spawn at @a pos.
    bool canSpawnEntry(ActorSpawnInfo* info, const sead::Vector3f& pos);
    /// Sets how many actors the current group spawns and how many of them hold a weapon.
    void setSpawnCounts(u8 spawn_count, u8 equip_weapon_count);
    void incrementGroup();
    /// Returns whether the current group must not spawn its actors.
    bool shouldSkipGroup(PlacementGroup* grp, bool check_exposure);
    s32 placeGroup(AutoPlacementFlowRes* res);
    /// Returns the placement type of the current group, or -1 if there is no current group.
    s32 getCurrentPlacementType();
    bool getActorToSpawn(sead::SafeString& name, sead::Matrix34f& mtx, sead::SafeString& unit_name,
                         s32& locator_type, s32& equip_limit, bool& near_create, s32& spawn_count,
                         bool& is_mimicry, s32& equip_index);
    void stepAllRaycasts();

    /// The placement thing that is currently being stepped.
    PlacementThing* getActiveThing() const { return mActiveThing; }
    /// Name of the group currently being placed.
    const sead::SafeString& getCurrentName() const { return mCurrentName; }
    /// Sets the item-use category used when picking a weighted weapon entry.
    void setItemUseCategory(s8 category) { mItemUse.setDirect(category); }

private:
    friend class AutoPlacementMgr;

    struct ObjectRef {
        ksys::map::Object* obj;
        void* _8;
    };

    /// Number of groups currently recorded in mGroups.
    s16 mNumGroups = 0;
    s16 mGroupIdx = -1;
    /// Grid cell (x, y) this placement belongs to.
    u8 mCellX = 0xFF;
    u8 mCellY = 0xFF;
    /// Number of frames to wait before stepping the spawn state again.
    u16 mWaitFrames = 0;
    /// Spawn setup state (0 = single entry, 1 = list built, 2 = done).
    u8 mState = 0;
    /// Whether the flow matched a spawn entry for the current group.
    u8 mbEntryMatched = 2;
    sead::BitFlag<u8> mNearFlag{};
    /// Item-use code passed to uking::pickRandomWeightedEntryByItemUse.
    /* 0xb */ sead::BitFlag<s8> mItemUse{};
    /// Index of the spawn info entry that is being processed.
    u8 mSpawnInfoIdx = 0;
    /// Number of ActorSpawnInfo entries in mSpawnInfo.
    u8 mNumSpawnInfo = 0;
    /// Locator index reported by the flow, or 0xffff if unused.
    /* 0xe */ u16 mSpawnLocatorIdx = 0;
    /// Additional flow output, or 0xff if unused.
    u8 mSpawnUnitIdx = 0;
    /// Identifier of the current placement; incremented on every reset.
    s32 mPlacementId = 0;
    sead::Buffer<ActorSpawnInfo> mSpawnInfo;
    sead::CriticalSection mCS{};
    sead::SafeArray<PlacementGroup, 0x100> mGroups{};
    /// Name of the group currently being placed.
    sead::SafeString mCurrentName{};
    PlacementThing mThing1{false};
    PlacementThing mThing2{false};
    PlacementThing mThing3{true};
    /// Placement that is currently being stepped.
    PlacementThing* mActiveThing;
    sead::Buffer<ObjectRef> mObjectRefs;
    /// Number of entries in mObjectRefs.
    u32 mNumObjectRefs = 0;

    /// Advances the round-robin cursor and returns the next spawn info that still has spawns left,
    /// or nullptr if every entry is exhausted.
    ActorSpawnInfo* getNextSpawnableEntry() {
        for (s32 i = 0; i < mNumSpawnInfo; ++i) {
            u8 idx = mSpawnInfoIdx + 1;
            if (static_cast<u8>(mNumSpawnInfo) <= idx)
                idx = 0;
            mSpawnInfoIdx = idx;
            ActorSpawnInfo& info = mSpawnInfo[idx];
            if (info.mMaxSpawns > info.mNumSpawned && info.mMaxAttempts > info.mNumAttempts &&
                info.flow != nullptr)
                return &info;
        }
        return nullptr;
    }
};
KSYS_CHECK_SIZE_NX150(AutoPlacement, 0x8b08);

}  // namespace uking
