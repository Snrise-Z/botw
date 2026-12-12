#include "KingSystem/System/StagePreActorCache.h"

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/Graphics/gfxForestRenderer.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Map/mapLazyTraverseList.h"
#include "KingSystem/Map/mapPlacement18.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMapMgr.h"
#include "KingSystem/Utils/HeapUtil.h"

namespace ksys {

SEAD_SINGLETON_DISPOSER_IMPL(StagePreActorCache)

void StagePreActorCache::init(sead::Heap* heap, sead::Heap* heap2) {
    mHeap = util::DualHeap::create(0x2800000, "StagePreActorCache", heap, heap2, 8,
                                   sead::Heap::cHeapDirection_Forward, false);
    mForestRendererHeap = util::DualHeap::create(0x1400000, "ForestRenderer", heap, heap2, 8,
                                                 sead::Heap::cHeapDirection_Forward, false);
    mHeap->enableLock(true);
    mForestRendererHeap->enableLock(true);
    mHeap2 = heap2;
}

void StagePreActorCache::reset() {
    delete mPa;
    delete mP18;
    delete mMgr;
    delete mObjects;
    delete mForestRenderer;
    mForestRenderer = nullptr;
}

void StagePreActorCache::loadMaps(const sead::SafeString& map_type) {
    if (map_type != "MainField" && map_type != "AocField" && map_type != "GameTestField" &&
        map_type != "GameTestField2" && map_type != "EngineTestField")
        return;

    reset();

    mMapType.copy(map_type);

    mForestRenderer = new (mForestRendererHeap) gfx::ForestRenderer;
    mForestRenderer->init(mForestRendererHeap, gfx::System::instance()->getModelSceneAt(0));

    mObjects = new (mHeap) map::LazyTraverseList(mHeap);

    mPa = new (mHeap) map::PlacementActors(mHeap, act::ActorCreator::instance(), 370000, mHeap2);

    mP18 = new (mHeap) map::Placement18(mHeap, mHeap2);
    mPa->mP18 = mP18;

    mMgr = new (mHeap) map::PlacementMapMgr(mHeap, this, mPa, mP18);
    map::PlacementMapMgr::sInstance = mMgr;

    mMgr->initForestRendererFiles(mHeap);
    mMgr->initStaticMaps(mHeap);

    mP18->nullsub_3771();

    mMapTypeChanged = false;
}

bool StagePreActorCache::isMapTypeEqual(const sead::SafeString& map_type) const {
    if (mMapTypeChanged)
        return false;

    return map_type == mMapType;
}

void StagePreActorCache::getMapType(sead::BufferedSafeString& map_type) const {
    map_type.copy(mMapType);
}

bool StagePreActorCache::getMapFileNameForPlayerPos(sead::BufferedSafeString& out) const {
    return false;
}

bool StagePreActorCache::getMapFileName(sead::BufferedSafeString& out, s32 column, s32 row) const {
    out.format("%c-%d/%c-%d", column + 'A', row + 1, column + 'A', row + 1);
    return true;
}

void StagePreActorCache::getMapSquareFromString(s32* column, s32* row,
                                                sead::SafeString& str) const {
    *column = str[0] - 'A';
    *row = str[2] - '1';
}

}  // namespace ksys
