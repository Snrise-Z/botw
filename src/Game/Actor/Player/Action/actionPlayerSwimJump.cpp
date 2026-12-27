#include "Game/Actor/Player/Action/actionPlayerSwimJump.h"

#include "Game/Actor/Player/actPlayer.h"

namespace uking::action {

PlayerSwimJump::PlayerSwimJump(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: Two combined flag writes replace five, and the yaw result is loaded earlier.
void PlayerSwimJump::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->mStateFlags |= 0x400 | 0x1000;
    getPlayer()->mPlayerFlags4 |= 0x80 | 0x100000 | 0x800000;
    getPlayer()->switchToAnimSequenceMaybe("SwimJumpSt", true, -1.0f);

    auto* player = getPlayer();
    player->decreaseStaminaForActionImpl(*mEnergyJump_s * player->getArmorSwimStaminaRateMaybe());
    getPlayer()->mFacingYawIdx = getPlayer()->getFacingYawIdx();
    getPlayer()->actionCommon();
}

void PlayerSwimJump::leave_() {}

bool PlayerSwimJump::isChangeable() const {
    return true;
}

void PlayerSwimJump::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mEnergyJump_s, "EnergyJump");
}

void PlayerSwimJump::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
