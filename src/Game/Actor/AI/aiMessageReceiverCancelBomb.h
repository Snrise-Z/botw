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

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed or derive from this one, like in the original. The translation unit that owns
// the vtable expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef MESSAGE_RECEIVER_CANCEL_BOMB_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverCancelBomb::~MessageReceiverCancelBomb() = default;
#endif

}  // namespace uking::ai
