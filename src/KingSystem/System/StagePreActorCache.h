#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Map/mapProperties.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {

namespace gfx {
class ForestRenderer;
}

namespace map {
class LazyTraverseList;
class PlacementActors;
class Placement18;
class PlacementMapMgr;
}  // namespace map

class StagePreActorCache : public map::MapProperties {
    SEAD_SINGLETON_DISPOSER(StagePreActorCache)
    StagePreActorCache() = default;

public:
    void init(sead::Heap* heap, sead::Heap* heap2);
    void reset();
    void loadMaps(const sead::SafeString& map_type);
    bool isMapTypeEqual(const sead::SafeString& map_type) const;

    map::LazyTraverseList* getObjects() const { return mObjects; }
    gfx::ForestRenderer* getForestRenderer() { return mForestRenderer; }
    map::Placement18* getPlacement18() const { return mP18; }

    void getMapType(sead::BufferedSafeString& map_type) const override;
    bool getMapFileNameForPlayerPos(sead::BufferedSafeString& out) const override;
    bool getMapFileName(sead::BufferedSafeString& out, s32 column, s32 row) const override;
    void getMapSquareFromString(s32* column, s32* row, sead::SafeString& str) const override;

private:
    map::PlacementActors* mPa = nullptr;             // 0x28
    map::PlacementMapMgr* mMgr = nullptr;            // 0x30
    map::Placement18* mP18 = nullptr;                // 0x38
    map::LazyTraverseList* mObjects = nullptr;       // 0x40
    gfx::ForestRenderer* mForestRenderer = nullptr;  // 0x48
    sead::Heap* mHeap = nullptr;                     // 0x50
    sead::Heap* mForestRendererHeap = nullptr;       // 0x58
    sead::Heap* mHeap2 = nullptr;                    // 0x60
    sead::FixedSafeString<64> mMapType;              // 0x68
    /// When set, isMapTypeEqual() reports a mismatch so the cached maps are reloaded.
    bool mMapTypeChanged = false;  // 0xc0
};
KSYS_CHECK_SIZE_NX150(StagePreActorCache, 0xc8);

}  // namespace ksys
