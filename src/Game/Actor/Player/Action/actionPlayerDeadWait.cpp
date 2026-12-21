#include "Game/Actor/Player/Action/actionPlayerDeadWait.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Event/eventDemoCall.h"

namespace uking::action {

PlayerDeadWait::PlayerDeadWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerDeadWait::enter_(ksys::act::ai::InlineParamPack* params) {
    // The state the player died in is remembered so that the dead animation can match it; the
    // flags are read before PlayerAction::enter_, which may change them.
    const bool was_climbing = static_cast<uking::act::Player*>(mActor)->isClimbing();
    const bool was_clinging_to_wall = static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 & 0x2;
    const bool was_swimming = static_cast<uking::act::Player*>(mActor)->isSwimming();

    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x80000000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x100;
    if (was_climbing)
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x80;
    if (was_clinging_to_wall)
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x2;
    if (was_swimming)
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x400;
}

void PlayerDeadWait::leave_() {}

void PlayerDeadWait::calc_() {
    uking::event::callPlayerGameOverDemo(static_cast<uking::act::Player*>(mActor));
}

bool PlayerDeadWait::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
