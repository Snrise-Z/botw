#include "Game/Actor/actMapConst.h"

#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::act {

MapConstActiveBase::MapConstActiveBase(const ksys::act::BaseProc::CreateArg& arg) : MapConst(arg) {}

MapConstActiveBase::~MapConstActiveBase() = default;

bool MapConstActiveBase::prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) {
    return MapConst::prepareInit_(heap, arg);
}

void MapConstActiveBase::onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) {
    MapConst::onPreDeleteStart_(arg);
}

void MapConstActiveBase::onDeleteRequested_(ksys::act::BaseProc::DeleteReason reason) {
    ksys::act::Actor::failedDelete();
    if (mMapObject)
        ksys::map::PlacementMgr::instance()->disableObjStaticCompound(mMapObject);
}

void MapConstActiveBase::enterCalcSetup() {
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

void MapConstActiveBase::onEnterCalcInit() {
    MapConst::onEnterCalcInit();
}

void MapConstActiveBase::preCalc() {
    MapConst::preCalc();
}

void MapConstActiveBase::postCalc() {
    MapConst::postCalc();
}

bool MapConstActiveBase::canWakeUp_() {
    const bool can_wake_up = ksys::act::Actor::canWakeUp_();

    ksys::map::Object* obj = mMapObject;
    if (obj) {
        if (obj->shouldSkipSpawn()) {
            ksys::map::PlacementMgr::instance()->disableObjStaticCompound(obj);
        } else if (can_wake_up) {
            ksys::map::PlacementMgr::instance()->disableObjStaticCompound_0(obj);
        }
    }

    return can_wake_up;
}

}  // namespace uking::act
