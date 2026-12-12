#pragma once

#include <prim/seadStorageFor.h>

#include "Game/Actor/AI/aiMessageReceiverBroadCast.h"
#include "Game/Actor/Action/actionMessageReceiverBroadCastUnregister.h"
#include "Game/Actor/System/actMessageSenderBroadCast.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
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

/// A registered actor, together with whether it has acknowledged the registration message.
struct RegistedActorEntry {
    /* 0x00 */ ksys::act::BaseProcLink link;
    /* 0x10 */ bool acked;
};
KSYS_CHECK_SIZE_NX150(RegistedActorEntry, 0x18);

/// Initialises the links of a 32-element RegistedActorEntry array.
void constructProcLinkArray32(RegistedActorEntry* entries);
/// Releases the links of a 32-element RegistedActorEntry array.
void destroyProcLinkArray32(RegistedActorEntry* entries);

/// A fixed-size array of registered actors. The entries are held in raw storage because their
/// links are initialised in place by constructProcLinkArray32() instead of being constructed
/// implicitly.
class RegistedActorLinks {
public:
    RegistedActorLinks() { constructProcLinkArray32(entries()); }
    ~RegistedActorLinks() { destroyProcLinkArray32(entries()); }

    RegistedActorEntry& operator[](s32 i) { return entries()[i]; }
    const RegistedActorEntry& operator[](s32 i) const { return entries()[i]; }

private:
    RegistedActorEntry* entries() { return *mStorage.data(); }
    const RegistedActorEntry* entries() const { return *mStorage.data(); }

    sead::StorageFor<RegistedActorEntry[0x20]> mStorage;
};
KSYS_CHECK_SIZE_NX150(RegistedActorLinks, 0x300);

/// Holds the actors that have registered themselves with an AI, and handles the
/// messages they exchange with it.
class RegistedActorSet : public MessageSenderBroadCast {
public:
    RegistedActorSet();
    explicit RegistedActorSet(ksys::act::Actor& actor);
    ~RegistedActorSet() override;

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
