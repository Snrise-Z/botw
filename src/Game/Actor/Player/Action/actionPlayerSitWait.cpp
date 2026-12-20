#include "Game/Actor/Player/Action/actionPlayerSitWait.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSitWait::PlayerSitWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSitWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x20000000;

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    if (auto* controller = mActor->getCharacterController())
        controller->setGravityFactor(0.0f);

    static_cast<uking::act::Player*>(mActor)->mStaminaAutoRecoverRate = *mAutoRecoverRate_s;
}

void PlayerSitWait::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();
    static_cast<uking::act::Player*>(mActor)->mDoCommand = 0;

    static_cast<uking::act::Player*>(mActor)->addPendingStaminaDeltaPerFrame(*mEnergyAutoRecover_s,
                                                                             false);

    if (uking::isPlayerActionButtonTrig(static_cast<uking::act::Player*>(mActor)->mController,
                                        0xe)) {
        uking::ui::requestDoCommand(static_cast<uking::act::Player*>(mActor)->mDoCommand);
        setFinished();
    }
}

void PlayerSitWait::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->setGravityFactor(1.0f);

    static_cast<uking::act::Player*>(mActor)->mStaminaAutoRecoverRate = 1.0f;
}

void PlayerSitWait::loadParams_() {
    getStaticParam(&mAutoRecoverRate_s, "AutoRecoverRate");
    getStaticParam(&mEnergyAutoRecover_s, "EnergyAutoRecover");
}

bool PlayerSitWait::isChangeable() const {
    return false;
}

}  // namespace uking::action
