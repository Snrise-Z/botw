#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

/// Tells nearby actors that the sender's weapon hit was blocked and dealt no damage.
class MessageSenderWeaponHitNoDamage : public MessageSender {
public:
    explicit MessageSenderWeaponHitNoDamage(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000b5;
};
KSYS_CHECK_SIZE_NX150(MessageSenderWeaponHitNoDamage, 0x18);

}  // namespace uking::act
