#include "KingSystem/Map/mapPlacement18.h"

#include <codec/seadHashCRC32.h>
#include "KingSystem/Map/mapPlacement18a.h"
#include "KingSystem/Map/mapRail.h"

namespace ksys::map {

// Type name hashes, computed by sinit_mapRail().
extern const u32 sGuideHash;
extern const u32 sRouteHash;
extern const u32 sConnectableHash;
// NavigationMeshRoad rails get their own allocation size; the leading zero is the first entry
// of the array that sinit_mapPlacementMapMgr() initialises alongside the hash.
static const u32 sNavigationMeshRoadHashes[] = {
    0, sead::HashCRC32::calcHash("NavigationMeshRoad", 0x12)};

Placement18::Placement18(sead::Heap* heap, sead::Heap* heap2) {
    if (!Placement18a::instance())
        Placement18a::createInstance(heap);

    mRailMaps = new (heap) sead::TreeMap<u32, RailMapPtr>();
    mRailMaps->allocBuffer(8, heap);

    mRoutes = new (heap) sead::PtrArray<sead::PtrArray<Rail>>();
    mConnectables = new (heap) sead::PtrArray<sead::PtrArray<Rail>>();
    mRoutes->allocBuffer(0x50, heap);
    mConnectables->allocBuffer(0x50, heap);

    for (s32 i = 0; i < 0x50; ++i) {
        auto* routes = new (heap) sead::PtrArray<Rail>();
        routes->allocBuffer(0x50, heap);
        mRoutes->pushBack(routes);

        auto* connectables = new (heap) sead::PtrArray<Rail>();
        connectables->allocBuffer(0x10, heap);
        mConnectables->pushBack(connectables);
    }
}

// NON_MATCHING: the generated code places the buffer-ready check before the node clearing
// (guarding both) instead of after it; the operations performed are identical.
Placement18::~Placement18() {
    Placement18a::deleteInstance();

    for (auto* node = mRailMaps->startIterating(); node; node = mRailMaps->nextNode(node)) {
        auto* map = node->value();
        for (auto* rail_node = map->startIterating(); rail_node;
             rail_node = map->nextNode(rail_node)) {
            delete rail_node->value();
        }
        map->clear();
        map->freeBuffer();
        delete map;
    }

    mRailMaps->clear();
    mRailMaps->freeBuffer();
    delete mRailMaps;

    for (s32 i = 0; i < 0x50; ++i) {
        auto* routes = mRoutes->at(i);
        for (auto it = routes->begin(), end = routes->end(); it != end; ++it)
            delete &*it;
        routes->freeBuffer();
        delete routes;

        auto* connectables = mConnectables->at(i);
        for (auto it = connectables->begin(), end = connectables->end(); it != end; ++it)
            delete &*it;
        connectables->freeBuffer();
        delete connectables;
    }

    mRoutes->freeBuffer();
    mConnectables->freeBuffer();
    delete mRoutes;
    delete mConnectables;
}

// NON_MATCHING: the generated code differs only in the strength reduction chosen for the
// free-list index and in one extra store that zero-initialises a new map node's key.
Rail* Placement18::parseRail(PlacementActors* pa, u32 idx, const sead::SafeString& unit_config_name,
                             MubinIter& iter, sead::Heap* heap) {
    const u32 hash = sead::HashCRC32::calcStringHash(unit_config_name);
    Rail* rail = Placement18a::instance()->createRail(hash, heap);
    rail->init(&iter, heap);

    if (sRouteHash == hash) {
        mRoutes->at(idx)->pushBack(rail);
        return rail;
    }
    if (sConnectableHash == hash) {
        mConnectables->at(idx)->pushBack(rail);
        return rail;
    }

    auto* node = mRailMaps->find(hash);
    if (!node) {
        auto* map = new (heap) RailMap();

        s32 capacity;
        if (sGuideHash == hash)
            capacity = 0x2d0;
        else if (sNavigationMeshRoadHashes[1] == hash)
            capacity = 0x80;
        else
            capacity = 0x20;

        map->allocBuffer(capacity, heap);
        mRailMaps->insert(hash, map);
        node = mRailMaps->find(hash);
    }
    node->value()->insert(rail->getHashId(), rail);
    return rail;
}

// Empty in the original; the name is inferred from the call sites that run it once the stage's
// maps have been loaded.
void Placement18::onMapsLoaded() {}

}  // namespace ksys::map
