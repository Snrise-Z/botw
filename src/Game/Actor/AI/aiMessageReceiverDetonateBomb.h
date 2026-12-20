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
    // Declared before the destructor so that receive() remains the key function and the vtable is
    // emitted in this class's own translation unit only.
    bool receive(const ksys::Message& message) override;
    // User-provided so that clang emits this class's own destructor instead of reusing the
    // identical destructor of the base class; the body itself does nothing.
    ~MessageReceiverDetonateBomb() override { (void)this; }
};
KSYS_CHECK_SIZE_NX150(MessageReceiverDetonateBomb, 0x38);

}  // namespace uking::ai
