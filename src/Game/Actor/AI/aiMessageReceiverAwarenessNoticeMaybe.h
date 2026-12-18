#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the awareness notice message (0x080000b3) sent by a linked actor.
class MessageReceiverAwarenessNoticeMaybe : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverAwarenessNoticeMaybe() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /* 0x38 */ ksys::act::BaseProcLink mNoticeLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverAwarenessNoticeMaybe, 0x48);

}  // namespace uking::ai
