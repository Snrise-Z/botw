#include "Game/Actor/Player/Action/actionPlayerAction.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

PlayerAction::PlayerAction(const InitArg& arg) : ActionEx(arg) {}

// NON_MATCHING: codegen only. The original merges the four 32-bit state-flag stores into two
// 8-byte stores starting at mStateFlags and computes their addresses separately, while this build
// merges them starting at mBeetleState and uses immediate offsets; the fields cleared, the
// conditions and the calls are identical.
void PlayerAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsASHoldEvent = false;

    // Actors that are inhibited by AI or that are registered on the map keep their squat state.
    if (mActor->getAiInhibitor() != nullptr ||
        (mActor->getMapObject() &&
         mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))) {
        const bool is_squatting = static_cast<uking::act::Player*>(mActor)->isSquatting();
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mStateFlags = 0;
        player->mPlayerFlags3 = 0;
        player->mPlayerFlags4 = 0;
        player->mPlayerFlags5 = 0;
        player->mBeetleState = 0;
        if (is_squatting)
            player->mStateFlags |= 4;
    } else {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mStateFlags = 0;
        player->mPlayerFlags3 = 0;
        player->mPlayerFlags4 = 0;
        player->mPlayerFlags5 = 0;
        player->mBeetleState = 0;
    }

    uking::act::setActorMaxFallSpeed60(mActor);
}

void PlayerAction::leave_() {
    ActionEx::leave_();
}

bool PlayerAction::checkASFinishedOrHoldEvent() {
    if (mActor->getASList()->isASFinished(0, 0)) {
        setFinished();
        return true;
    }

    if (mActor->getASList()->invokeSequenceCallback(2, nullptr, 0, 0,
                                                    &ksys::as::getASEventForSecondSlot, 0, true)) {
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x8000000;
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x10000000;
        mIsASHoldEvent = true;
        return true;
    }

    return false;
}

void PlayerAction::calc_() {
    ActionEx::calc_();
}

}  // namespace uking::action
