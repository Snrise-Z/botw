#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageAck;
class MessageTransceiverBase;
namespace act {
class Actor;
class ActorLinkConstDataAccess;
class BaseProcLink;
}  // namespace act
}  // namespace ksys

namespace uking::act {

class MessageSender {
public:
    MessageSender(ksys::MessageTransceiverBase* transceiver, ksys::MessageType type)
        : mTransceiver(transceiver), mMessageType(type) {}
    // Restoring the vtable is observable to the compiler only when the body has a side effect;
    // this no-op keeps MessageSender's vtable store in derived destructors.
    virtual ~MessageSender() {
        mTransceiver = static_cast<ksys::MessageTransceiverBase*>(mTransceiver);
    }

    /// Returns a pointer to the sender-specific user data that is attached to outgoing messages.
    virtual void* getUserData() = 0;

    bool sendMessage(const ksys::MesTransceiverId& dest, bool ack);
    bool sendMessageToActor(ksys::act::Actor& actor, bool ack);
    bool sendMessageToProcLink(ksys::act::BaseProcLink* link, bool ack);
    bool sendMessageToAccessor(ksys::act::ActorLinkConstDataAccess& accessor, bool ack);

    bool sendMessageOnProcessingThread(const ksys::MesTransceiverId& dest, bool ack);
    bool sendMessageToActorOnProcessingThread(ksys::act::Actor& actor, bool ack);
    bool sendMessageToProcLinkOnProcessingThread(ksys::act::BaseProcLink* link, bool ack);
    bool sendMessageToAccessorOnProcessingThread(ksys::act::ActorLinkConstDataAccess& accessor,
                                                 bool ack);

    /// Handles an acknowledgement for a message sent by this sender. Returns whether the ack was
    /// meant for this sender.
    bool handleAck(const ksys::MessageAck& ack);

    // 0x08
    ksys::MessageTransceiverBase* mTransceiver = nullptr;
    // 0x10
    ksys::MessageType mMessageType;
    // 0x14
    bool mAckSuccess = false;
};
KSYS_CHECK_SIZE_NX150(MessageSender, 0x18);

}  // namespace uking::act
