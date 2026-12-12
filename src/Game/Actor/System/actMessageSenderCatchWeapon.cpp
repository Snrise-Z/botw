#include "Game/Actor/System/actMessageSenderCatchWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

MessageSenderCatchWeapon::MessageSenderCatchWeapon(ksys::act::Actor& actor)
    : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

void* MessageSenderCatchWeapon::getUserData() {
    return &mPayload;
}

}  // namespace uking::act
