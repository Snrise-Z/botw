#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message (0x0800003c) that registers a remote bomb with its manager, and
/// remembers the manager's user data pointer.
class MessageReceiverBombRegisterMaybe : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverBombRegisterMaybe() override;

    bool receive(const ksys::Message& message) override;

    /// The user data pointer attached to the registration message. The sender stores a pointer
    /// to this field as the message's user data.
    /* 0x38 */ void* mUserData{};

private:
    static constexpr u32 cMessageType = 0x0800003c;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBombRegisterMaybe, 0x40);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed or derive from this one, like in the original. The translation unit that owns
// the vtable expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef MESSAGE_RECEIVER_BOMB_REGISTER_MAYBE_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverBombRegisterMaybe::~MessageReceiverBombRegisterMaybe() = default;
#endif

}  // namespace uking::ai
