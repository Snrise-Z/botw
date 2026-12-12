#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageAck;
namespace act {
class ActorLinkConstDataAccess;
class BaseProcLink;
}  // namespace act
}  // namespace ksys

namespace uking::act {

/// Base class for the small objects actors use to send one specific message type.
///
/// The message's user data is whatever the derived class returns from getUserData().
class MessageSender {
public:
    MessageSender(ksys::act::Actor& actor, const ksys::MessageType& type)
        : mTransceiver(&actor.mMsgTransceiver), mType(type) {}

    virtual ~MessageSender() {}

    /// @return the data to use as the message's user data, or nullptr if there is none.
    virtual void* getUserData() = 0;

    bool sendMessage(const ksys::MesTransceiverId& dest, bool ack);
    bool sendMessageOnProcessingThread(const ksys::MesTransceiverId& dest, bool ack);
    bool sendMessageToActor(ksys::act::Actor* actor, bool ack);
    bool sendMessageToActorOnProcessingThread(ksys::act::Actor* actor, bool ack);
    bool sendMessageToProcLink(const ksys::act::BaseProcLink& link, bool ack);
    bool sendMessageToProcLinkOnProcessingThread(const ksys::act::BaseProcLink& link, bool ack);
    bool sendMessageToAccessor(ksys::act::ActorLinkConstDataAccess& accessor, bool ack);
    bool sendMessageToAccessorOnProcessingThread(ksys::act::ActorLinkConstDataAccess& accessor,
                                                 bool ack);
    bool handleAck(const ksys::MessageAck& ack);

protected:
    /* 0x08 */ ksys::MessageTransceiverBase* mTransceiver;
    /* 0x10 */ ksys::MessageType mType;
    /* 0x14 */ bool mSucceeded = false;
};
KSYS_CHECK_SIZE_NX150(MessageSender, 0x18);

}  // namespace uking::act
