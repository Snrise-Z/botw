#include "KingSystem/ActorSystem/actActorSystem.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actBaseProcCreateTask.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectGenGroup.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementAreaMgr.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/System/SystemTimers.h"

namespace ksys::act {

SEAD_SINGLETON_DISPOSER_IMPL(ActorSystem)

// NON_MATCHING: instruction scheduling and register allocation differ (the RTTI static
// initialisation is ordered before the null check, and the distance clamp is expressed with
// fmaxnm instead of a conditional select). The values and control flow are identical.
bool needToFreezeSceneForActorCreate(BaseProcCreateTask* task, sead::Vector3f* pos) {
    if (!task || !sead::IsDerivedFrom<ManagedTask>(task))
        return false;

    map::Object* obj = task->getMapObject();
    if (!obj)
        return false;

    map::ObjectLinkData* link_data = obj->getLinkData();
    if (link_data && link_data->mGenGroup) {
        map::GenGroup* group = link_data->mGenGroup;

        bool result;
        if (group->mLastUpdateFrame == SystemTimers::instance()->mFrameCounter)
            result = false;
        else
            result = link_data->updateGenGroupTimer(pos);

        f32 dist = group->mDistanceToLoadSphere;
        if (dist >= 1000.0f)
            dist = -1.0f;
        task->setDistanceToLoadSphere(dist);
        return result;
    }

    const auto fail = [&]() {
        task->setDistanceToLoadSphere(-1.0f);
        return false;
    };

    if (obj->getHardModeFlags().isOn(map::Object::HardModeFlag::ActorCreated))
        return fail();

    {
        map::PlacementActors* actors = map::PlacementMgr::instance()->mPlacementActors;
        s32 idx = obj->getActorDataIdx();
        if (idx >= 6000)
            idx = 0;

        if (actors->mActorData[idx].mFlags.isOnBit(map::ActorData::Flag::Dragon))
            return fail();
    }

    if (!obj->getActorFlags8().isOn(map::ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall))
        return fail();

    if (obj->shouldSkipSpawn())
        return fail();

    if (sead::SafeString(obj->getUnitConfigName()).endsWith("_Trunk") ||
        sead::SafeString(obj->getUnitConfigName()).endsWith("_Stump") ||
        sead::SafeString(obj->getUnitConfigName()).startsWith("Weapon_") ||
        sead::SafeString(obj->getUnitConfigName()).startsWith("Animal_"))
        return fail();

    {
        map::PlacementActors* actors = map::PlacementMgr::instance()->mPlacementActors;
        s32 idx = obj->getActorDataIdx();
        if (idx >= 6000)
            idx = 0;

        map::ActorData& data = actors->mActorData[idx];
        if (data.mFlags.isOnBit(map::ActorData::Flag::IgnoreBoundingAtAreaCulling) &&
            !data.mFlags.isOnBit(map::ActorData::Flag::NpcOrNonGanonAndNonGuardianEnemy))
            return fail();

        sead::Vector3f obj_pos = obj->getTranslate();
        f32 scale = data.mBoundingForTraverse * obj->getScale().x;
        if (actors->mAreaMgr->boundsChecking(&obj_pos, &scale, obj, false))
            return fail();
    }

    if (obj->getDispDistance(false, false) > 1000.0f)
        return fail();

    const f32 dx = pos->x - obj->getTranslate().x;
    const f32 dz = pos->z - obj->getTranslate().z;
    f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);
    dist -= f32(s16(obj->getTraverseDistInt()));

    task->setDistanceToLoadSphere(dist > 0.0f ? dist : 0.0f);
    return dist <= 0.0f;
}

}  // namespace ksys::act
