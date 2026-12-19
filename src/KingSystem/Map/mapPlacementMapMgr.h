#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include "KingSystem/Map/mapPlacementMap.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class FarActorMerge;
}  // namespace ksys::act

namespace ksys::res {
class Placement;
}  // namespace ksys::res

namespace ksys::map {

class MapProperties;
class Placement18;
class PlacementActors;
class PlacementTree;
class Rail;

class PlacementMap;

class PlacementMapMgr {
    class PlacementMapArray {
    public:
        PlacementMapArray() = default;
        ~PlacementMapArray() = default;

        sead::PtrArray<PlacementMap> mMaps;  // 0x00
        sead::PtrArray<PlacementMap> mPtrs;  // 0x10
        PlacementActors* mPa;                // 0x20
        res::Placement* mPlacement;          // 0x28
        res::Handle mRes;                    // 0x30
        Placement18* mP18;                   // 0x80
        s32 mRoutePointCapacity = 0;         // 0x88
        s32 _8c;                             // 0x8c
        void* mRoutePointBuffer = nullptr;   // 0x90
    };
    KSYS_CHECK_SIZE_NX150(PlacementMapArray, 0x98);

public:
    PlacementMapMgr(sead::Heap* heap, MapProperties* mapProps, PlacementActors* pa,
                    Placement18* p18);
    ~PlacementMapMgr();

    friend class PlacementMgr;

    bool isShrineOrDivineBeast() const { return mIsShrineOrDivineBeast; }
    MapProperties* getMapProperties() const { return mMapProps; }

    void initForestRendererFiles(sead::Heap* heap);
    void initStaticMaps(sead::Heap* heap);

    void updateHkscLoadStatusesMaybe();
    void routeStuff(void* tera_system);

    void updateMapArrayPtrsForPosition(s32 column, s32 row);
    void unloadMapsThatAreTooFar();
    void updateNeedLoadDynMapCounts(s32 x, s32 z);
    bool isDynamicLoadedAtPosition(const sead::Vector3f& pos, bool fallback);
    /// Runs the dynamic map load/unload pass around the given map cell.
    void updateDynamicMaps(f32 x, f32 z, s32 column, s32 row, PlacementTree* tree);

    /// Returns the map with the given index, or the first map of the buffer if the index is out
    /// of range; the result may be null if no maps were allocated yet.
    PlacementMap* getMap(s32 idx);

    void* parseRoute(sead::Heap* heap, u32* hash, Rail* rail);

private:
    void removeInnerData();
    void loadStaticMaps_();
    void parseStaticMaps_(sead::Heap* heap);

    sead::Buffer<PlacementMap> mMaps;    // 0x00
    MapProperties* mMapProps;            // 0x10
    s32 mNumStaticMaps;                  // 0x18
    s32 mNumMaps;                        // 0x1c
    PlacementMapArray mMapArray;         // 0x20
    act::FarActorMerge* mFarActorMerge;  // 0xb8
    s32 mNeedLoadDynMap;                 // 0xc0
    s32 mNeedLoadDynMapPhysics;          // 0xc4
    bool mIsShrineOrDivineBeast;         // 0xc8
    bool mIsShrine;                      // 0xc9
    /// Whether the maps' load/unload state has to be re-evaluated. Cleared at the end of a
    /// load/unload pass.
    bool mMapsDirty;  // 0xca
};

KSYS_CHECK_SIZE_NX150(PlacementMapMgr, 0xd0);

/// The placement map manager for the map unit that is currently loaded.
/// Set by PlacementMgr::createMapsAndInitAndStartPlacementThread and StagePreActorCache::loadMaps.
extern PlacementMapMgr* sPlacementMapMgr;

}  // namespace ksys::map
