#include "Game/Actor/Action/actionEventSendCatchWeaponMsgToPlayer.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

EventSendCatchWeaponMsgToPlayer::EventSendCatchWeaponMsgToPlayer(const InitArg& arg)
    : ksys::act::ai::Action(arg), mMsgSender(*mActor) {}

EventSendCatchWeaponMsgToPlayer::~EventSendCatchWeaponMsgToPlayer() = default;

bool EventSendCatchWeaponMsgToPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventSendCatchWeaponMsgToPlayer::loadParams_() {}

bool EventSendCatchWeaponMsgToPlayer::oneShot_() {
    auto* actor = mActor;
    if (ksys::act::isWeaponProfile(actor)) {
        if (auto* player = uking::act::PlayerInfo::instance()->getPlayer()) {
            uking::act::acquireProcLinkLocked(&mMsgSender.getProcLink(), actor);
            mMsgSender.sendMessageToActor(*player, true);
        }
    }
    return true;
}

}  // namespace uking::action
