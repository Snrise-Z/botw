#include "Game/Actor/Player/Action/actionPlayerTwiceJump.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerTwiceJump::PlayerTwiceJump(const InitArg& arg) : PlayerFall(arg) {}

void PlayerTwiceJump::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerFall::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x10000000;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x2;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x20000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x4;

    if (auto* cc = mActor->getCharacterController()) {
        cc->setJumping(true);
        cc->setJumpHeight(*mJumpHeight_s *
                          static_cast<uking::act::Player*>(mActor)->getStatusEffectSpeedImpl());
    }

    static_cast<uking::act::Player*>(mActor)->mJumpStaggerTimer.reset(4.0f);
}

void PlayerTwiceJump::leave_() {}

void PlayerTwiceJump::loadParams_() {
    PlayerFall::loadParams_();
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

bool PlayerTwiceJump::isFinished() const {
    return static_cast<uking::act::Player*>(mActor)->isSurfingOnGround();
}

void PlayerTwiceJump::calc_() {
    static_cast<uking::act::Player*>(mActor)->updateJumpStagger();
    PlayerFall::calc_();

    if (static_cast<uking::act::Player*>(mActor)->isBowEquipmentType()) {
        static_cast<uking::act::Player*>(mActor)->updateBowAimChargeShoot(false);

        auto* player = static_cast<uking::act::Player*>(mActor);
        if (player->mEquipmentTypeName == player->getEquipmentTypeName(0) &&
            !(player->mPlayerFlags0 & 8)) {
            setFinished();
            return;
        }

        if (uking::act::playerIsReloadingOrChargingOrShootingBow(mActor))
            static_cast<uking::act::Player*>(mActor)->rotateYawTowardsDir();
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

bool PlayerTwiceJump::isChangeable() const {
    return true;
}

}  // namespace uking::action
