#include "Game/Actor/Player/Action/actionPlayerGuardJustFall.h"

#include "Game/Actor/Player/actPlayer.h"

namespace uking::action {

PlayerGuardJustFall::PlayerGuardJustFall(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGuardJustFall::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x2;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("GuardJust", true, -1.0f);
}

void PlayerGuardJustFall::leave_() {}

void PlayerGuardJustFall::calc_() {
    checkASFinishedOrHoldEvent();

    if (static_cast<uking::act::Player*>(mActor)->isSurfingOnGround())
        setFinished();
}

bool PlayerGuardJustFall::isChangeable() const {
    return false;
}

}  // namespace uking::action
