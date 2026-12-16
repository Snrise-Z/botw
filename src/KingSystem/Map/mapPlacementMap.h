#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <heap/seadHeap.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMapMgr.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/Patrol.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class StaticCompound;
class StaticCompoundRigidBodyGroup;
}  // namespace ksys::phys

namespace uking::behavior {
class OnChangeXLinkCreateForLocator;
}

namespace ksys::act {
class ActorCreator;
}  // namespace ksys::act

namespace ksys::map {

class Object;
class Placement18;
class PlacementMapMgr;
class PlacementActors;

class PlacementMap {
    friend class PlacementMapMgr;
    friend class PlacementMgr;
    friend class uking::behavior::OnChangeXLinkCreateForLocator;
    friend class ksys::act::ActorCreator;

    struct HkscRes {
    public:
        enum class Status : int {
            Unloaded = 0,   // No StaticCompound resource.
            Loading = 1,    // Resource load requested.
            Parsed = 2,     // Parsed and objects assigned, not added to the world yet.
            InWorld = 3,    // StaticCompound added to the physics world.
            Unloading = 4,  // Removal from the world requested.
            Removed = 5,    // Removed from the world, actor ids not reset yet.
        };

        HkscRes() = default;
        ~HkscRes() = default;

        void cleanup();

        res::Handle mRes;
        Status mStatus;
    };
    KSYS_CHECK_SIZE_NX150(HkscRes, 0x58);

    enum class InitStatus : int {
        None = 0,
        StaticLoaded = 1,
        DynamicLoadStarted = 2,
        DynamicLoaded = 3,
        /// Dynamic map objects have spawned; their static compound instances were disabled and
        /// the static compound actors are being removed.
        DynamicUnloadStarted = 4,
        /// The static compound actors are gone; the dynamic group is released next.
        DynamicUnloaded = 5,
    };
    KSYS_CHECK_SIZE_NX150(InitStatus, 4);

    // Rename when better information is available
    enum class MapObjStatus : int {
        Loading = 0,
        Ready = 1,
        NotReady = 2,
    };

public:
    PlacementMap();
    ~PlacementMap();

private:
    bool loadStaticMap_(bool load);
    void doLoadStaticMap_(bool load);

    bool parseStaticMap_(sead::Heap* heap, u8* data);
    void parseMap_(sead::Heap* heap, u8* data, int group, u32 idx);

    bool loadDynamicMap();

    MapObjStatus parseDynamicMap();

    void resetDynamic();
    void unload();
    void unloadStaticMubin();
    /// Whether every dynamic group actor that was requested to spawn has finished spawning.
    bool checkDynamicGroupActorsSpawned();
    /// Clears the pending static compound instance enable requests of the dynamic group.
    void clearDynamicGroupStaticCompoundRequests();
    int traverseStuff(sead::Vector3f* vec, PlacementActors* pa, int id);

    phys::StaticCompoundRigidBodyGroup* getFieldBodyGroup(int field_group_idx);
    void cleanupPhysics();
    bool loadStaticCompound(int hksc_idx, bool is_auto_gen_mu, bool req_arg_8);
    MapObjStatus parseStaticCompound(int hksc_idx);
    void updateObjectCollisionAndId(int id, Object* obj);
    void unloadHksc(int hksc_idx);
    bool clearStaticCompoundActorId(int id);
    /// Whether @a x, @a z lies inside the static compound cell @a idx of this map square.
    bool isPositionInStaticCompoundRange(int idx, f32 x, f32 z);
    bool staticCompoundStuff(int sc_id, bool cleanup);
    int doSomethingStaticCompound(int hksc_idx);
    bool isDynamicLoaded(const sead::Vector3f& pos);
    void setStaticCompoundInstanceEnabled(Object* obj, bool enabled);
    /// Releases the dynamic group's objects and detaches their actors' placement objects.
    void releaseDynamicGroup();

    void init(int idx, int map_kind, s8 column, s8 row, const sead::SafeString& mubin_path,
              const sead::SafeString& folder_and_file, int open_world_map_idx,
              bool skip_load_static_map);

    int getStaticCompoundIdFromPosition(const sead::Vector3f& pos) const;
    int getStaticCompoundIdFromPosition(float x, float z) const;
    int getStaticCompoundIdFromPosition(const Object& object) const;

    u8 _0;
    u8 mSkipLoadStaticMap;
    bool mStaticMapLoaded;
    bool mStaticMapParsed;
    u16 _04;
    s16 _06;
    sead::FixedSafeString<128> mMubinPath;
    sead::FixedSafeString<128> mFolderAndFile;
    u32 mIdx;
    sead::SafeArray<HkscRes, 4> mRes;
    res::Handle mStaticMubinRes;
    res::Handle mDynamicMubinRes;
    int mDynamicGroupIdx;
    int mParsedNumStaticObjs;
    int mNumStaticObjs;
    InitStatus mInitStatus;
    s8 mCol;
    s8 mRow;
    u16 _352;
    sead::Matrix34f mMat;
    int mDistanceToCurrentMapUnit;
    // Map kind returned by MapProperties (0 = static map square, 2 = distance view map,
    // 3 = physics-only map). A value of 1 means field body group 0 can be addressed directly.
    u32 mMapKind;  // 0x388
    // Index of the map within its kind (dynamic maps or physics-only maps); -1 for static maps.
    u32 mOpenWorldMapIdx;  // 0x38c
    PlacementActors* mPa;
    PlacementMapMgr* mMgr;
    Placement18* mP18;
    sead::Buffer<void*> mRoutes;
    int mNumRoutes;
    int gap_38c;
    sead::CriticalSection mCs;
};

KSYS_CHECK_SIZE_NX150(PlacementMap, 0x400);

}  // namespace ksys::map
