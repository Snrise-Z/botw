#include "Game/Actor/Player/Action/actionPlayerWaterFallJump.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerWaterFallJump::PlayerWaterFallJump(const InitArg& arg) : PlayerAction(arg) {}

void PlayerWaterFallJump::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x2;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x8000;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SwimWaterfallJump", true,
                                                                        -1.0f);

    auto* cc = mActor->getCharacterController();
    if (cc) {
        cc->setJumping(true);
        if (ksys::gdt::getFlag_Water_Relic_PlayerInBattleArea(false)) {
            if (static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 & 0x01000000)
                cc->setJumpHeight(*mJumpHeightWithZora_s);
            else
                cc->setJumpHeight(*mJumpHeightWaterRemain_s);
        } else {
            cc->setJumpHeight(*mJumpHeight_s);
        }
    }

    auto* player = static_cast<uking::act::Player*>(mActor);
    const float* jump_speed = mJumpSpeedF_s;
    player->mWaterFallClimbSpeed.value = *jump_speed;
    player->mWaterFallClimbSpeed.prev_value = *jump_speed;
}

void PlayerWaterFallJump::calc_() {
    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (mActor->getVelocity().y <= 0.01f)
        setFinished();
}

void PlayerWaterFallJump::leave_() {
    static_cast<uking::act::Player*>(mActor)->clearMoveStateFlagsMaybe();
}

bool PlayerWaterFallJump::isChangeable() const {
    return false;
}

void PlayerWaterFallJump::loadParams_() {
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpHeightWaterRemain_s, "JumpHeightWaterRemain");
    getStaticParam(&mJumpHeightWithZora_s, "JumpHeightWithZora");
}

}  // namespace uking::action
