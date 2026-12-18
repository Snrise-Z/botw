#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::act {

/// Base class for small objects that receive a single, specific message type sent by an actor.
///
/// The payload of the message is copied into member variables by receive(). The link stored
/// here is the actor that the payload refers to, and the source is the message's sender.
class MessageReceiverLink {
public:
    virtual ~MessageReceiverLink() = default;

    /// Copies the message's payload into this object.
    /// @return true if the message was handled.
    virtual bool receive(const ksys::Message& message) = 0;

    /// Clears the payload that receive() copied into this receiver. The default implementation
    /// does nothing; receivers that store a payload override it.
    virtual void resetPayload() {}

public:
    /* 0x08 */ ksys::act::BaseProcLink mLink;
    /* 0x18 */ ksys::MesTransceiverId mSource;
    /* 0x30 */ bool mReceived{};
    // No code accesses these three bytes: they only reserve the space up to 0x34 so that a
    // derived receiver can store its payload at 0x34 with a type wider than a byte without
    // overlapping mReceived.
    /* 0x31 */ u8 _31[3];
};
KSYS_CHECK_SIZE_NX150(MessageReceiverLink, 0x38);

}  // namespace uking::act
