#include "Game/Actor/Player/Action/actionPlayerSwimMove.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actYawIdx.h"

namespace uking::action {

namespace {

bool isAttentionSwim(act::Player* player) {
    return isPlayerActionButtonHold(player->mController, 13) && !player->isSubjectiveView() &&
           !(player->mPlayerFlags & 0x2000) && !player->isDashing();
}

}  // namespace

PlayerSwimMove::PlayerSwimMove(const InitArg& arg) : PlayerAction(arg) {}

bool PlayerSwimMove::isChangeable() const {
    return true;
}

// NON_MATCHING: Caching the player folds flag writes and reloads; yaw matrix terms are reordered.
void PlayerSwimMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    auto* player = static_cast<act::Player*>(mActor);
    player->mStateFlags |= 0x400 | 0x10;
    player->mPlayerFlags3 |= 0x200;

    if (!isAttentionSwim(player))
        player->mFacingYawIdx = player->getFacingYawIdx();
    act::makeYawMatrix(player->mYawMtx, player->getFacingYawIdx());
}

void PlayerSwimMove::leave_() {}

void PlayerSwimMove::loadParams_() {
    getStaticParam(&mMaxSpeedF_s, "MaxSpeedF");
    getStaticParam(&mMaxSpeedS_s, "MaxSpeedS");
    getStaticParam(&mMaxSpeedB_s, "MaxSpeedB");
    getStaticParam(&mMaxSpeedDash_s, "MaxSpeedDash");
    getStaticParam(&mEnergyMove_s, "EnergyMove");
    getStaticParam(&mEnergyDash_s, "EnergyDash");
    getStaticParam(&mDecSpeedRate_s, "DecSpeedRate");
}

void PlayerSwimMove::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
