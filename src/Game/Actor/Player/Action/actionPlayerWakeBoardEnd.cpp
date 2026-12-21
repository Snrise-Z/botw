#include "Game/Actor/Player/Action/actionPlayerWakeBoardEnd.h"

#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerRagdollPhysics.h"
#include "Game/Actor/Player/actWakeBoardPhysics.h"

namespace uking::action {

PlayerWakeBoardEnd::PlayerWakeBoardEnd(const InitArg& arg) : PlayerAction(arg) {}

void PlayerWakeBoardEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("Wait", true, -1.0f);

    if (auto* physics =
            static_cast<uking::act::Player*>(mActor)->getRagdollPhysics()->mWakeBoardPhysics) {
        if (physics->mFlags & 1) {
            physics->stop();
            static_cast<uking::act::Player*>(mActor)->resetConnectedCalcChild(false);
            static_cast<uking::act::Player*>(mActor)->rotateUpToDirection(
                sead::Vector3f(0.0f, 1.0f, 0.0f), 2.0f);
        }
    }

    static_cast<uking::act::Player*>(mActor)->sheatheShield();
}

void PlayerWakeBoardEnd::leave_() {}

void PlayerWakeBoardEnd::loadParams_() {}

void PlayerWakeBoardEnd::calc_() {
    setFinished();
}

bool PlayerWakeBoardEnd::isChangeable() const {
    return false;
}

}  // namespace uking::action
