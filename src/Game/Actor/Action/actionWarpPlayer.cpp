#include "Game/Actor/Action/actionWarpPlayer.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Scene/SceneMgr.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

WarpPlayer::WarpPlayer(const InitArg& arg) : DestPlayerWarpBase(arg) {}

// The explicit member destructor calls keep the generated destructor identical to the original;
// the SafeString destructors are trivial, so this is equivalent to the implicit calls.
WarpPlayer::~WarpPlayer() {
    mWarpDestMapName_d.~SafeStringBase();
    mWarpDestPosName_d.~SafeStringBase();
}

bool WarpPlayer::init_(sead::Heap* heap) {
    return DestPlayerWarpBase::init_(heap);
}

void WarpPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    DestPlayerWarpBase::enter_(params);
}

void WarpPlayer::leave_() {
    DestPlayerWarpBase::leave_();
}

void WarpPlayer::loadParams_() {
    DestPlayerWarpBase::loadParams_();
    getDynamicParam(&mWarpDestMapName_d, "WarpDestMapName");
    getDynamicParam(&mWarpDestPosName_d, "WarpDestPosName");
}

void WarpPlayer::calc_() {
    DestPlayerWarpBase::calc_();
}

// NON_MATCHING: only register allocation and store scheduling differ. The original packs the
// destination matrix into wider vector stores and keeps the map position in different registers;
// the computed matrix is identical. Codegen only.
void WarpPlayer::calcWarpDestMtx() {
    auto* scene = SceneMgr::instance();
    if (!scene)
        return;

    sead::Vector3f map_pos[2];
    if (!scene->getMapPosition(mWarpDestPosName_d, map_pos, scene->getStageName(),
                               &mWarpDestMapName_d))
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return;

    const f32 scale = act::getActorScale(&accessor).x;
    mWarpDestMtx.makeSRT(sead::Vector3f(scale, scale, scale),
                         sead::Vector3f(0.0f, sead::Mathf::deg2rad(map_pos[1].y), 0.0f),
                         map_pos[0]);
}

bool WarpPlayer::isWarpDestValid() {
    return true;
}

}  // namespace uking::action
