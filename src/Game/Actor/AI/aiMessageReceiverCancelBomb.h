#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message that cancels a bomb (0x08000004).
class MessageReceiverCancelBomb : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverCancelBomb() override;

    bool receive(const ksys::Message& message) override;

private:
    static constexpr u32 cMessageType = 0x08000004;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverCancelBomb, 0x38);

#ifndef MESSAGE_RECEIVER_CANCEL_BOMB_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverCancelBomb::~MessageReceiverCancelBomb() = default;
#endif

}  // namespace uking::ai
