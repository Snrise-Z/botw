#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actLifeRecoverParams.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends the life recovery parameters to the actor linked to the sender.
class MessageSenderLifeRecoverParams : public uking::act::MessageSender {
public:
    explicit MessageSenderLifeRecoverParams(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {
        mParams = {};
    }

    void* getUserData() override;

    /// Copies @a params into the message payload.
    void setParams(const ksys::act::LifeRecoverParams& params);

private:
    static constexpr u32 cMessageType = 0x080000dd;

    /// Payload: the computed life recovery parameters.
    /* 0x18 */ ksys::act::LifeRecoverParams mParams;
};
KSYS_CHECK_SIZE_NX150(MessageSenderLifeRecoverParams, 0x30);

}  // namespace uking::ai
