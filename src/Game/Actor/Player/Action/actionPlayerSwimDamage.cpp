#include "Game/Actor/Player/Action/actionPlayerSwimDamage.h"

#include "Game/Actor/Player/actPlayer.h"

namespace uking::action {

PlayerSwimDamage::PlayerSwimDamage(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: The swimming and damage state bits are set with one combined mask.
void PlayerSwimDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->mStateFlags |= 0x400 | 0x80000000;
    getPlayer()->mPlayerFlags4 |= 0x80;
    getPlayer()->switchToAnimSequenceMaybe("DamageS", true, -1.0f);
}

void PlayerSwimDamage::leave_() {}

void PlayerSwimDamage::calc_() {
    getPlayer()->applyAnimDrivenVelocityToMove();
    checkASFinishedOrHoldEvent();
    getPlayer()->actionCommon();
}

bool PlayerSwimDamage::isChangeable() const {
    return false;
}

}  // namespace uking::action
