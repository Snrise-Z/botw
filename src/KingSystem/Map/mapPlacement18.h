#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <container/seadTreeMap.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::map {

class MubinIter;
class PlacementActors;
class Rail;
class RailConnectablePoint;
class RailPoint;

using RailPtr = Rail*;

/// Maps a rail hash to the rail with that hash.
using RailMap = sead::TreeMap<u32, RailPtr>;
using RailMapPtr = RailMap*;

/// Holds the rails that were parsed from the stage mubin files.
class Placement18 {
public:
    Placement18(sead::Heap* heap, sead::Heap* heap2);
    ~Placement18();

    Rail* parseRail(PlacementActors* pa, u32 idx, const sead::SafeString& unit_config_name,
                    MubinIter& iter, sead::Heap* heap);
    Rail* findRail(const u32& hash);
    Rail* getRail(const sead::SafeString& name);

    /// Returns the rail connectable point closest to @a pos. The map squares around the square
    /// that contains @a pos are searched, up to @a max_ring_x squares in x and @a max_ring_z
    /// squares in z.
    RailConnectablePoint* findNearestRailPoint(const sead::Vector3f& pos, s32 max_ring_x,
                                               s32 max_ring_z);
    /// Returns the rail with the given unique name that has a point closest to @a pos.
    Rail* findRailByUniqueName(const sead::SafeString& name, const sead::Vector3f& pos);
    /// Returns a random point on a rail route whose route id contains @a route_id.
    RailPoint* findRandomRailPointForRouteId(const sead::SafeString& route_id);
    /// Returns a point of a rail route whose check point name contains @a name.
    RailPoint* findRailPointForCheckPointName(const sead::SafeString& name);

    /// Hook called once all of the stage's maps have been loaded. The original has an empty body,
    /// so it does nothing in the release build; the name is inferred from its call sites
    /// (StagePreActorCache::loadMaps and PlacementMgr::initAndStartPlacementThread).
    void onMapsLoaded();

    /// Resolve links at both ends once all of the stage's rails have been loaded.
    void resolveRailJunctions(sead::Heap* heap);
    Rail* findJunctionRail(s32 square, u32 type_hash, const u32& hash) const;

private:
    Rail* findJunctionRailInSquare(s32 square, u32 type_hash, const u32& hash) const;

    /// Maps the hash of a rail's unit config name to the rails of that type.
    sead::TreeMap<u32, RailMapPtr>* mRailMaps = nullptr;  // 0x00
    /// Route and connectable rails, stored per map square.
    sead::PtrArray<sead::PtrArray<Rail>>* mRoutes = nullptr;        // 0x08
    sead::PtrArray<sead::PtrArray<Rail>>* mConnectables = nullptr;  // 0x10
};

KSYS_CHECK_SIZE_NX150(Placement18, 0x18);

}  // namespace ksys::map
