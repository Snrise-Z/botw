#include "Game/Actor/Player/Action/actionPlayerCutReverse.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/System/Rumble.h"

namespace uking::action {

PlayerCutReverse::PlayerCutReverse(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: pure codegen. The compiler loads the actor pointer and the yaw index returned by
// getFacingYawIdx in the opposite order before storing it in mFacingYawIdx; the calls, the values
// and the control flow are identical.
void PlayerCutReverse::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x1000000;
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("CutReverse", true, -1.0f);
    const uking::act::YawIdx yaw_idx = static_cast<uking::act::Player*>(mActor)->getFacingYawIdx();
    static_cast<uking::act::Player*>(mActor)->mFacingYawIdx = yaw_idx;
    static_cast<uking::act::Player*>(mActor)->actionCommon();
    ksys::Rumble::instance()->start(1, 1);
}

void PlayerCutReverse::leave_() {}

void PlayerCutReverse::calc_() {
    static_cast<uking::act::Player*>(mActor)->applyAnimDrivenVelocityToMove();
    checkASFinishedOrHoldEvent();
    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

bool PlayerCutReverse::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
