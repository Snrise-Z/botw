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
    virtual int receive(const ksys::Message& message) = 0;

    virtual void resetPayload() {}

protected:
    /* 0x08 */ ksys::act::BaseProcLink mLink;
    /* 0x18 */ ksys::MesTransceiverId mSource;
    /* 0x30 */ bool mReceived{};
    // The padding keeps the payload at 0x34 and stops the compiler from placing derived members
    // in the base class's tail padding.
    /* 0x31 */ u8 _31[3];
    // A byte payload is used by the byte-message receivers, a float payload by the
    // follow-ratio receiver; the two share the payload slot at 0x34.
    /* 0x34 */ union {
        u8 mPayload;
        f32 mPayloadFloat;
    };
};
KSYS_CHECK_SIZE_NX150(MessageReceiverLink, 0x38);

}  // namespace uking::act
