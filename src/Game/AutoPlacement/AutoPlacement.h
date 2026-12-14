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
    sead::SafeString mUnitName;
    u32 _10;
    u32 _14;
    u8 _18;
    u8 _19;
    /// Number of actors to spawn from this group.
    u8 mSpawnCount;
    /// Number of actors in this group that are spawned holding a weapon.
    u8 mEquipWeaponActorCount;
    /// Placement type reported by the flow resource.
    u8 mPlacementType;
    /// Spawn locator type; 0xff if the group has no locator.
    u8 mSpawnType;
    u8 _1e;
    u8 _1f{};
    /// Index into AutoPlacement::mObjectRefs, or -1 if unused.
    s16 mObjectRefIndex;
    u16 _22{};
    /// Number of held actors that died before they could be released.
    u8 mNumDead;
    u8 _25{};
    void* _28;
    void* _30;
    void* _38;
    void* _40;
    void* _48;
    void* _50;
    void* _58;
    void* _60;
    void* _68;
    /// The "RideList" actor name associated with this group.
    sead::SafeString mRideList;
    /// Number of actors currently spawned from this group.
    sead::Atomic<u32> mNumSpawned{};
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
        : mDelegate{this, &PlacementThing::sub_7100650C28}, mbSweepSearch(sweep_search) {}

    bool invoke();
    bool stepGroundAndWaterRay();
    void stepRaycast();
    void sub_7100650C28(ksys::phys::RigidBody*);
    const char* getCurrentGroundMat() const;
    const char* getCurrentWaterSubMat() const;

private:
    friend class AutoPlacement;

    ksys::phys::RayCastForRequest* mRaycast{};
    /// Whether the raycast found a valid position.
    u8 mbHit{};
    u8 mUnderwater{};
    u8 mHitTree{};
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

class AutoPlacement {
public:
    AutoPlacement();
    ~AutoPlacement();

    bool sub_710064CBFC(sead::Heap* heap, u8 flag, s32 num_spawn, s32 num_obj);
    u32 sub_710064CD80(u32, u32);
    void reset(bool force);

    bool hasNearbyPlacedActorWithNameInGroup(const sead::SafeString& name,
                                             const sead::Vector3f& pos, f32& distance);

    /// Finds the spawnable entry nearest to @a pos and writes it to @a out_pos.
    ActorSpawnInfo* findNearestSpawnableEntry(sead::Vector3f* out_pos, f32* out_distance,
                                              const sead::SafeString& name,
                                              const sead::Vector3f& pos);

    void setSpawnInfo(const sead::SafeString& name, s32 count);
    void buildSpawnInfoList(u8 a, u8 b, bool c);
    void sub_710064DA54();
    void collectNearbyPlacementLocators(sead::PtrArrayImpl* arrays, const sead::Vector3f& pos);

    bool stepSpawnState();
    bool stepRandomPosRaycast(const sead::Vector3f* pos);
    void startFlowForNextEntry();

    bool sub_710064E178(const sead::SafeString& name, u32 placement_type,
                        const sead::Vector3f& pos);
    bool sub_710064EF24(ActorSpawnInfo* info, const sead::Vector3f& pos);
    void sub_710064F744(u8 a1, u8 a2);
    void incrementGroup();
    bool sub_7100650144(PlacementGroup* grp, bool check_exposure);
    s32 placeGroup(AutoPlacementFlowRes* res);
    s32 sub_7100650908();
    bool getActorToSpawn(sead::SafeString& name, sead::Matrix34f& mtx, sead::SafeString& unit_name,
                         s32& locator_type, s32& equip_limit, bool& near_create, s32& spawn_count,
                         bool& is_mimicry, s32& equip_index);
    void stepAllRaycasts();
    void sub_7100650C28(ksys::phys::RigidBody* rb);

private:
    friend class AutoPlacementMgr;

    struct ObjectRef {
        ksys::map::Object* obj;
        void* _8;
    };

    s16 _0 = 0;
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
    /// Item-use code passed to uking::pickRandomWeightedEntryByItemUse; bit 0 is set when the
    /// raycast hit an AirWallHorse.
    /* 0xb */ sead::BitFlag<s8> mItemUse{};
    u8 _c = 0;
    /// Number of ActorSpawnInfo entries in mSpawnInfo.
    u8 mNumSpawnInfo = 0;
    u8 _e = 0;
    u8 _f = 0;
    u8 _10 = 0;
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
};
KSYS_CHECK_SIZE_NX150(AutoPlacement, 0x8b08);

}  // namespace uking
