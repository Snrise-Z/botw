#include "Game/Actor/Action/actionReviveEnemies.h"

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace uking::action {

ReviveEnemies::ReviveEnemies(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ReviveEnemies::~ReviveEnemies() = default;

bool ReviveEnemies::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ReviveEnemies::oneShot_() {
    auto* placement_actors = ksys::map::PlacementMgr::instance()->mPlacementActors;
    placement_actors->mLock.readLock();

    const s32 num_groups = placement_actors->getNumGroups();
    for (s32 group_idx = 0; group_idx < num_groups; ++group_idx) {
        const s32 num_objs = placement_actors->getNumObjs(group_idx);
        for (s32 obj_idx = 0; obj_idx < num_objs; ++obj_idx) {
            auto* obj = placement_actors->getObj(group_idx, obj_idx);
            if (obj == nullptr)
                continue;

            const auto& data = placement_actors->mActorData[obj->getActorDataIdx()];

            const char* profile_name = nullptr;
            if (!ksys::act::InfoData::instance()->getActorProfile(&profile_name,
                                                                  data.mActorName.cstr()))
                continue;

            const sead::SafeString profile(profile_name);
            if (profile == "Enemy" || profile == "GiantEnemy" || profile == "Guardian" ||
                profile == "GuardianComponent" || profile == "LastBoss" || profile == "GelEnemy" ||
                profile == "EnemySwarm" || profile == "SiteBoss" || profile == "Sandworm" ||
                profile == "Dragon") {
                obj->setRevivalFlagValue(false);
            }
        }
    }

    placement_actors->mLock.readUnlock();
    return true;
}

void ReviveEnemies::loadParams_() {}

}  // namespace uking::action
