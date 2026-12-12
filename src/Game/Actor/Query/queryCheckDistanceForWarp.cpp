#include "Game/Actor/Query/queryCheckDistanceForWarp.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Scene/SceneMgr.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::query {

CheckDistanceForWarp::CheckDistanceForWarp(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckDistanceForWarp::~CheckDistanceForWarp() = default;

int CheckDistanceForWarp::doQuery() {
    return isPlayerFarFromWarpDest();
}

// NON_MATCHING: the accessor temporary gets a different stack frame slot and the addresses of
// the stage and map names are computed in the other order; semantically identical.
bool CheckDistanceForWarp::isPlayerFarFromWarpDest() {
    auto* scene = SceneMgr::instance();
    if (!scene)
        return true;

    sead::Vector3f warp_pos;
    if (!scene->getMapPosition(mWarpDestPosName, &warp_pos, scene->getStageName(),
                               &mWarpDestMapName))
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return true;

    const sead::Vector3f& player_pos = accessor.getActorMtx().getTranslation();
    const float dx = player_pos.x - warp_pos.x;
    const float dz = player_pos.z - warp_pos.z;
    return !(sead::Mathf::sqrt(dx * dx + dz * dz) < 500.0f);
}

void CheckDistanceForWarp::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "WarpDestMapName");
    loadString(arg.param_accessor, "WarpDestPosName");
}

void CheckDistanceForWarp::loadParams() {
    getDynamicParam(&mWarpDestMapName, "WarpDestMapName");
    getDynamicParam(&mWarpDestPosName, "WarpDestPosName");
}

}  // namespace uking::query
