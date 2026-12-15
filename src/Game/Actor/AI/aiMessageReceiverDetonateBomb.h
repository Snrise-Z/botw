#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "detonate bomb" message sent to an actor that owns a bomb.
class MessageReceiverDetonateBomb : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverDetonateBomb() override;

    int receive(const ksys::Message& message) override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverDetonateBomb, 0x38);

}  // namespace uking::ai
