#include "Game/Actor/System/actMessageSenderCatchWeapon.h"

namespace uking::act {

MessageSenderCatchWeapon::MessageSenderCatchWeapon(ksys::act::Actor& actor)
    : MessageSender(actor, cMessageType) {}

// NON_MATCHING: clang elides the store of MessageSender's vtable pointer at the end of the
// destructor (it considers the store dead) and tail-calls the payload's BaseProcLink destructor.
MessageSenderCatchWeapon::~MessageSenderCatchWeapon() = default;

void* MessageSenderCatchWeapon::getUserData() {
    return &mPayload;
}

}  // namespace uking::act
