#pragma once

#include "Game/Actor/AI/aiMessageReceiverBroadCast.h"
#include "Game/Actor/Action/actionMessageReceiverBroadCastUnregister.h"
#include "Game/Actor/System/actMessageSenderBroadCast.h"
#include "Game/Actor/System/actRegistedActorLinks.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
class MessageAck;
struct MessageType;
namespace act {
class Actor;
}  // namespace act
}  // namespace ksys

namespace uking::act {

/// Holds the actors that have registered themselves with an AI, and handles the
/// messages they exchange with it.
class RegistedActorSet : public MessageSenderBroadCast {
public:
    RegistedActorSet();
    explicit RegistedActorSet(ksys::act::Actor& actor);
    ~RegistedActorSet() override;

    /// Sets the actor this set belongs to. Used when the actor is not available at construction.
    void setProc(ksys::act::Actor* proc) {
        mProc = proc;
        mTransceiver = &proc->getMessageTransceiver();
    }

    /// Links the sender's proc link to the actor this set belongs to.
    /// @param teachSelfRegistedActor copied to mTeachSelfRegistedActor, which controls calc().
    void acquire(bool teachSelfRegistedActor);

    /// Sends a registration message to every registered actor that has not acknowledged one yet.
    void calc();

    /// Handles a registration or unregistration broadcast.
    bool handleMessage(const ksys::Message& message);

    /// Handles an acknowledgement for a registration message sent by calc().
    bool handleAck(const ksys::MessageAck& ack);

    /// Sends a message of the given type to every registered actor on the processing thread.
    void sendMessageToAll(const ksys::MessageType& type, void* userData);

    /* 0x30 */ RegistedActorLinks mLinks;

private:
    /* 0x330 */ ksys::act::Actor* mProc = nullptr;
    /* 0x338 */ ai::MessageReceiverBroadCast mReceiver;
    /* 0x388 */ action::MessageReceiverBroadCastUnregister mUnregisterReceiver;
    /* 0x3d8 */ bool mTeachSelfRegistedActor = false;
};
KSYS_CHECK_SIZE_NX150(RegistedActorSet, 0x3e0);

}  // namespace uking::act
