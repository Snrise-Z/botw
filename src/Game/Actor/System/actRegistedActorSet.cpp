#include "Game/Actor/System/actRegistedActorSet.h"

#include <new>

#include "Game/Actor/AI/aiMessageReceiverBroadCast.h"
#include "Game/Actor/Action/actionMessageReceiverBroadCastUnregister.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageAck.h"

namespace uking::act {

// TODO: give this message type a proper name once its sender is decompiled.
static constexpr u32 cUnregisterMessageType = 0x8000041;

// NON_MATCHING: the compiler also emits a vtable for RegistedActorSet and stores its address,
// whereas the original reuses the base class's vtable. Codegen only.
RegistedActorSet::RegistedActorSet() = default;

// NON_MATCHING: same vtable difference as the default constructor. Codegen only.
RegistedActorSet::RegistedActorSet(ksys::act::Actor& actor)
    : MessageSenderBroadCast(actor), mProc(&actor) {}

// NON_MATCHING: same vtable difference as the constructors. Codegen only.
RegistedActorSet::~RegistedActorSet() = default;

void RegistedActorSet::acquire(bool teachSelfRegistedActor) {
    ksys::act::Actor* proc = mProc;
    mPayload.lock.lock();
    mPayload.link.acquire(proc, false);
    mPayload.lock.unlock();
    mTeachSelfRegistedActor = teachSelfRegistedActor;
}

// NON_MATCHING: the loop index is strength-reduced to a running byte offset instead of being
// multiplied by the element stride. Codegen only.
void RegistedActorSet::calc() {
    if (!mTeachSelfRegistedActor)
        return;

    for (s32 i = 0; i < 0x20; ++i) {
        if (mLinks[i].link.hasProcInCalcState() && !mLinks[i].acked)
            sendMessageToProcLink(&mLinks[i].link, true);
    }
}

// NON_MATCHING: the loop index is strength-reduced to a running byte offset instead of being
// multiplied by the element stride, and the stack frame is laid out differently. Codegen only.
bool RegistedActorSet::handleMessage(const ksys::Message& message) {
    if (mReceiver.receive(message)) {
        for (s32 i = 0; i < 0x20; ++i) {
            if (!mReceiver.mPayload.link.hasProcInCalcState())
                return true;
            if (mLinks[i].link == mReceiver.mPayload.link)
                return true;
            if (!mLinks[i].link.hasProcInCalcState()) {
                mLinks[i].link = mReceiver.mPayload.link;
                mLinks[i].acked = false;
                return true;
            }
        }
        return false;
    }

    if (message.getType().value != cUnregisterMessageType)
        return false;

    auto* payload =
        static_cast<action::MessageReceiverBroadCastUnregister::Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mUnregisterReceiver.mPayload.link = payload->link;
    payload->lock.unlock();

    mUnregisterReceiver.mReceived = true;
    mUnregisterReceiver.mSource = message.getSource();

    for (s32 i = 0; i < 0x20; ++i) {
        if (mLinks[i].link == mUnregisterReceiver.mPayload.link) {
            mLinks[i].link.reset();
            mLinks[i].acked = false;
            return true;
        }
    }
    return false;
}

// NON_MATCHING: the loop index is strength-reduced to a running byte offset instead of being
// multiplied by the element stride. Codegen only.
bool RegistedActorSet::handleAck(const ksys::MessageAck& ack) {
    if (ack.getType().value != cMessageType)
        return false;

    for (s32 i = 0; i < 0x20; ++i) {
        if (!mLinks[i].link.hasProcInCalcState())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLinks[i].link, &accessor);

        const ksys::MesTransceiverId& dest = ack.getDestination();
        const ksys::MesTransceiverId* id = accessor.getMessageTransceiverId();
        if (dest.queue_id == id->queue_id && dest.id == id->id) {
            if (ack.isDestinationValid())
                mLinks[i].acked = true;
            return true;
        }
    }
    return false;
}

// NON_MATCHING: the loop index is strength-reduced to a running byte offset instead of being
// multiplied by the element stride. Codegen only.
void RegistedActorSet::sendMessageToAll(const ksys::MessageType& type, void* userData) {
    for (s32 i = 0; i < 0x20; ++i) {
        if (!mLinks[i].link.hasProcInCalcState())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLinks[i].link, &accessor);
        mProc->getMessageTransceiver().sendMessageOnProcessingThread(
            *accessor.getMessageTransceiverId(), type, userData, false);
    }
}

void constructProcLinkArray32(RegistedActorEntry* entries) {
    for (s32 i = 0; i < 0x20; ++i)
        new (&entries[i].link) ksys::act::BaseProcLink();
}

void destroyProcLinkArray32(RegistedActorEntry* entries) {
    for (s32 i = 0x1f; i >= 0; --i)
        entries[i].link.reset();
}

}  // namespace uking::act
