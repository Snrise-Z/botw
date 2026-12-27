#include "Game/Actor/Player/Action/actionPlayerSwimLand.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

PlayerSwimLand::PlayerSwimLand(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSwimLand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->mStateFlags |= 0x400;
    getPlayer()->switchToAnimSequenceMaybe("SwimWait", true, -1.0f);
    auto& speed = getPlayer()->mWaterFallClimbSpeed;
    speed.value = 0.3f;
    speed.prev_value = 0.3f;
    getPlayer()->mActionTimer.reset(15.0f);
}

void PlayerSwimLand::leave_() {}

// NON_MATCHING: The yaw and basis matrix products use different registers and scheduling.
void PlayerSwimLand::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    cc->getRigidBody()->getCenterOfMassInWorld();
    auto* player = getPlayer();
    sead::Matrix34f basis;
    basis.setMul(player->mYawMtx, sead::Matrix34f(player->mBasisRot));
    player->mBasis = basis;
    getPlayer()->actionCommon();

    auto& timer = getPlayer()->mActionTimer;
    if (timer.value <= sead::Mathf::epsilon())
        setFinished();
    else
        timer.update();
}

bool PlayerSwimLand::isChangeable() const {
    return false;
}

}  // namespace uking::action
