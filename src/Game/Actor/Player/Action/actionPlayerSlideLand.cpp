#include "Game/Actor/Player/Action/actionPlayerSlideLand.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerSlideLand::PlayerSlideLand(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSlideLand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x8000000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x80;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SlideLand", true, -1.0f);

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value *= 0.5f;
        player->mWaterFallClimbSpeed.prev_value = player->mWaterFallClimbSpeed.value;
    }
}

// NON_MATCHING: Player::getFacingYawIdx hands its result back through a hidden return slot in the
// original while the declaration used here returns a plain s32; the rest is register allocation.
void PlayerSlideLand::calc_() {
    static_cast<uking::act::Player*>(mActor)->mWaterFallClimbSpeed.chase(0.0f, 0.04f);

    if (mActor->getASList()->isASFinished(0, 0)) {
        static_cast<uking::act::Player*>(mActor)->mFacingYawIdx =
            static_cast<uking::act::Player*>(mActor)->getFacingYawIdx();
        setFinished();
    } else if (mActor->getASList()->invokeSequenceCallback(
                   2, nullptr, 0, 0, &ksys::as::getASEventForSecondSlot, 0, true)) {
        mIsASHoldEvent = true;
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

// NON_MATCHING: Player::getFacingYawIdx hands its result back through a hidden return slot in the
// original while the declaration used here returns a plain s32.
void PlayerSlideLand::leave_() {
    static_cast<uking::act::Player*>(mActor)->mFacingYawIdx =
        static_cast<uking::act::Player*>(mActor)->getFacingYawIdx();
}

bool PlayerSlideLand::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
