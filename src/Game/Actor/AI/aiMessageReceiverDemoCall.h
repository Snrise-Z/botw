#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the demo-call message (0x08000044), which carries the proc link of the actor this
/// actor should link itself to.
class MessageReceiverDemoCall : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverDemoCall() override;

    bool receive(const ksys::Message& message) override;

private:
    static constexpr u32 cMessageType = 0x08000044;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverDemoCall, 0x38);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed the receiver (e.g. ~AssassinMiddleAzitoRootAccept), like in the original. The
// translation unit that owns the vtable expands it out of line so the standalone complete-object
// destructor is still emitted.
#ifndef MESSAGE_RECEIVER_DEMO_CALL_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverDemoCall::~MessageReceiverDemoCall() = default;
#endif

}  // namespace uking::ai
