#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <container/seadTreeMap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::map {

class MubinIter;
class PlacementActors;
class Rail;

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

    /// Hook called once all of the stage's maps have been loaded. The original has an empty body,
    /// so it does nothing in the release build; the name is inferred from its call sites
    /// (StagePreActorCache::loadMaps and PlacementMgr::initAndStartPlacementThread).
    void onMapsLoaded();

    void x(sead::Heap* heap);

private:
    /// Maps the hash of a rail's unit config name to the rails of that type.
    sead::TreeMap<u32, RailMapPtr>* mRailMaps = nullptr;  // 0x00
    /// Route and connectable rails, stored per map square.
    sead::PtrArray<sead::PtrArray<Rail>>* mRoutes = nullptr;        // 0x08
    sead::PtrArray<sead::PtrArray<Rail>>* mConnectables = nullptr;  // 0x10
};

KSYS_CHECK_SIZE_NX150(Placement18, 0x18);

}  // namespace ksys::map
