#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "prey dead" message (0x080000a4) sent by MessageSenderPreyDead.
///
/// The payload is a link to the prey that died, followed by the sender-specific data, which is
/// copied into this object while the payload's spin lock is held.
class MessageReceiverPreyDead : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverPreyDead() override = default;

    int receive(const ksys::Message& message) override;

private:
    /// Copy of the prey link from the payload; the base link is only updated from it once the
    /// whole payload has been read.
    /* 0x38 */ ksys::act::BaseProcLink mPayloadLink;
    /* 0x48 */ u8 _48[0x20];
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPreyDead, 0x68);

}  // namespace uking::ai
