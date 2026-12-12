#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
namespace act {
class BaseProcLink;
}  // namespace act
}  // namespace ksys

namespace uking::act {

class MessageSender {
public:
    MessageSender(ksys::MessageTransceiverBase* transceiver, ksys::MessageType type)
        : mTransceiver(transceiver), mMessageType(type) {}
    virtual ~MessageSender() = default;

    /// Returns a pointer to the sender-specific user data that is attached to outgoing messages.
    virtual void* getUserData() = 0;

    bool sendMessageToProcLink(ksys::act::BaseProcLink* link, bool ack);

    // 0x08
    ksys::MessageTransceiverBase* mTransceiver = nullptr;
    // 0x10
    ksys::MessageType mMessageType;
    // 0x14
    u8 mField_14 = 0;
};
KSYS_CHECK_SIZE_NX150(MessageSender, 0x18);

}  // namespace uking::act
