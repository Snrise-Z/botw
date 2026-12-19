#include "Game/Actor/AI/aiKeeseSwarmNormal.h"

#include <math/seadMatrix.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

KeeseSwarmNormal::KeeseSwarmNormal(const InitArg& arg) : EnemyNormal(arg) {}

KeeseSwarmNormal::~KeeseSwarmNormal() = default;

bool KeeseSwarmNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void KeeseSwarmNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

void KeeseSwarmNormal::calc_() {
    EnemyNormal::calc_();
}

void KeeseSwarmNormal::leave_() {
    EnemyNormal::leave_();
}

void KeeseSwarmNormal::loadParams_() {
    EnemyNormal::loadParams_();
}

// NON_MATCHING: the boolean result is materialised into a single register and returned through a
// shared epilogue instead of through separate return blocks; the logic is identical.
bool KeeseSwarmNormal::isOutsideTerritory(const sead::Vector3f& pos, ksys::act::BaseProcLink& link,
                                          bool x) {
    if (!x) {
        if (isActorInNonAutoPlacementArea(mActor))
            return true;
    }

    if (!link.hasProcInCalcState())
        return false;

    if (!isInTerritory(pos, link))
        return true;

    return false;
}

bool KeeseSwarmNormal::isInTerritory(const sead::Vector3f& pos, ksys::act::BaseProcLink& link) {
    sead::Vector3f center;
    getTerritoryCenterPos(&center);

    const f32 area = getTerritoryAreaForTarget(&link);
    const f32 area_sq = area * area;
    const bool has_proc = link.hasProc();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    const sead::Matrix34f* mtx = &accessor.getActorMtx();

    const f32 dx = center.x - pos.x;
    const f32 dz = center.z - pos.z;
    if (!(dx * dx + dz * dz < area_sq))
        return false;

    if (has_proc) {
        const f32 mtx_x = mtx->m[0][3];
        const f32 mtx_z = mtx->m[2][3];
        const f32 ax = center.x - mtx_x;
        const f32 az = center.z - mtx_z;
        if (!(ax * ax + az * az < area_sq))
            return false;
    }

    return !isPosInNonAutoPlacementArea(pos);
}

}  // namespace uking::ai
