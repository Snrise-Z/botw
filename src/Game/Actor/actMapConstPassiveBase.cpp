#include "Game/Actor/actMapConst.h"

#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::act {

MapConstPassiveBase::MapConstPassiveBase(const ksys::act::BaseProc::CreateArg& arg)
    : MapConst(arg) {}

bool MapConstPassiveBase::prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) {
    return MapConst::prepareInit_(heap, arg);
}

void MapConstPassiveBase::onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) {
    MapConst::onPreDeleteStart_(arg);
}

void MapConstPassiveBase::onDeleteRequested_(ksys::act::BaseProc::DeleteReason reason) {
    ksys::act::Actor::failedDelete();
    if (mMapObject)
        ksys::map::PlacementMgr::instance()->disableObjStaticCompound(mMapObject);
}

void MapConstPassiveBase::enterCalcSetup() {
    MapConst::enterCalcSetup();

    if (!mMapObject)
        return;

    if (!mMapObject->getFlags().isOn(ksys::map::Object::Flag::KeepPhysicsActive)) {
        ksys::map::PlacementMgr::instance()->disableObjStaticCompound_0(mMapObject);
        return;
    }

    if (getPhysics())
        getPhysics()->addToWorld();
}

void MapConstPassiveBase::onEnterCalcInit() {
    MapConst::onEnterCalcInit();
}

void MapConstPassiveBase::preCalc() {
    MapConst::preCalc();
}

void MapConstPassiveBase::postCalc() {
    MapConst::postCalc();
}

}  // namespace uking::act
