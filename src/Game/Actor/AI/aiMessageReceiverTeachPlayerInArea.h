#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "teach player in area" message (0x080000b8) sent by
/// MessageSenderTeachPlayerInArea. The payload is the player's proc link, protected by a spin
/// lock.
class MessageReceiverTeachPlayerInArea : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverTeachPlayerInArea() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /* 0x38 */ ksys::act::BaseProcLink mPlayerLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverTeachPlayerInArea, 0x48);

}  // namespace uking::ai
