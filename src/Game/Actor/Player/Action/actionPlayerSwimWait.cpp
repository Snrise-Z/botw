#include "Game/Actor/Player/Action/actionPlayerSwimWait.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"

namespace uking::action {

PlayerSwimWait::PlayerSwimWait(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: Caching the player folds the state writes and schedules yaw basis loads earlier.
void PlayerSwimWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    auto* player = getPlayer();
    player->mStateFlags |= 0x400 | 0x10;
    player->mPlayerFlags3 |= 0x200;
    player->mPlayerFlags4 |= 0x80;

    sead::Vector3f forward;
    player->mYawMtx.getBase(forward, 2);
    forward.normalize();
    getPlayer()->mFacingYawIdx = sead::Mathf::atan2Idx(forward.x, forward.z);
    getPlayer()->switchToAnimSequenceMaybe("SwimWait", true, -1.0f);
}

void PlayerSwimWait::leave_() {}

bool PlayerSwimWait::isChangeable() const {
    return true;
}

void PlayerSwimWait::loadParams_() {
    getStaticParam(&mEnergyWait_s, "EnergyWait");
    getStaticParam(&mDecSpeedRate_s, "DecSpeedRate");
}

void PlayerSwimWait::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
