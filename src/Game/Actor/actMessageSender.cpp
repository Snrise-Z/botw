#include "Game/Actor/actMessageSender.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageAck.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"

namespace uking::act {

// NON_MATCHING: the deleting destructor variant keeps the vptr store below, whereas the original
// drops it because the object is about to be freed; the destructor itself matches. The same
// store also survives in the derived classes' deleting destructors.
MessageSender::~MessageSender() {
#ifdef MATCHING_HACK_NX_CLANG
    // The class has a single vtable, so clang considers the generated vptr store to be dead and
    // drops it. The barrier keeps the store so the destructor matches the original.
    asm("" ::: "memory");
#endif
}

bool MessageSender::sendMessage(const ksys::MesTransceiverId& dest, bool ack) {
    mAckSuccess = false;
    if (!mTransceiver)
        return false;

    return mTransceiver->sendMessage(dest, mMessageType, getUserData(), ack);
}

bool MessageSender::sendMessageToActor(ksys::act::Actor& actor, bool ack) {
    return sendMessage(*actor.getMessageTransceiver().getId(), ack);
}

bool MessageSender::sendMessageToProcLink(ksys::act::BaseProcLink* link, bool ack) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return sendMessage(*accessor.getMessageTransceiverId(), ack);
}

bool MessageSender::sendMessageToAccessor(ksys::act::ActorLinkConstDataAccess& accessor, bool ack) {
    return sendMessage(*accessor.getMessageTransceiverId(), ack);
}

bool MessageSender::sendMessageOnProcessingThread(const ksys::MesTransceiverId& dest, bool ack) {
    mAckSuccess = false;
    if (!mTransceiver)
        return false;

    return mTransceiver->sendMessageOnProcessingThread(dest, mMessageType, getUserData(), ack);
}

bool MessageSender::sendMessageToActorOnProcessingThread(ksys::act::Actor& actor, bool ack) {
    return sendMessageOnProcessingThread(*actor.getMessageTransceiver().getId(), ack);
}

bool MessageSender::sendMessageToProcLinkOnProcessingThread(ksys::act::BaseProcLink* link,
                                                            bool ack) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return sendMessageOnProcessingThread(*accessor.getMessageTransceiverId(), ack);
}

bool MessageSender::sendMessageToAccessorOnProcessingThread(
    ksys::act::ActorLinkConstDataAccess& accessor, bool ack) {
    return sendMessageOnProcessingThread(*accessor.getMessageTransceiverId(), ack);
}

bool MessageSender::handleAck(const ksys::MessageAck& ack) {
    if (ack.getType().value != mMessageType.value)
        return false;
    if (ack.getUserData() != getUserData())
        return false;

    mAckSuccess = ack.isDestinationValid() && ack.isSuccess();
    return true;
}

}  // namespace uking::act
