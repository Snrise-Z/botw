#include "Game/Actor/AI/aiUtil.h"

#include <math/seadVector.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

/// Used by the "or empty" target-link accessors when the actor has no target.
ksys::act::BaseProcLink sEmptyTargetLink;

const sead::Vector3f* getEnemyTargetField454(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(actor);
    ksys::act::BaseProcLink* link = enemy ? &enemy->getTargetInfo().mTargetLink : &sEmptyTargetLink;

    if (!link->hasProc())
        return &sead::Vector3f::zero;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return &ksys::act::acc::getField44C_Vec3(accessor);
}

}  // namespace uking::ai
