#include "Game/Actor/Action/actionRegistedActorBroadCastMessage.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

RegistedActorBroadCastMessage::RegistedActorBroadCastMessage(const InitArg& arg)
    : RegistedActorSetActionBase(arg) {}

RegistedActorBroadCastMessage::~RegistedActorBroadCastMessage() = default;

bool RegistedActorBroadCastMessage::init_(sead::Heap* heap) {
    return RegistedActorSetActionBase::init_(heap);
}

void RegistedActorBroadCastMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    RegistedActorSetActionBase::enter_(params);
}

void RegistedActorBroadCastMessage::leave_() {
    RegistedActorSetActionBase::leave_();
}

void RegistedActorBroadCastMessage::loadParams_() {
    RegistedActorSetActionBase::loadParams_();
}

void RegistedActorBroadCastMessage::calc_() {
    RegistedActorSetActionBase::calc_();
}

// NON_MATCHING: clang strength-reduces the registered actor index to a running byte offset instead
// of multiplying by the element stride, and allocates registers differently. Codegen only.
bool RegistedActorBroadCastMessage::handleMessage_(const ksys::Message& message) {
    if (RegistedActorSetActionBase::handleMessage_(message))
        return true;

    for (s32 i = 0; i < 0x20; ++i) {
        if (!mRegistedActorSet.mLinks[i].link.hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mRegistedActorSet.mLinks[i].link, &accessor);

        const ksys::MesTransceiverId& source = message.getSource();
        const ksys::MesTransceiverId* dest = accessor.getMessageTransceiverId();
        if (source.queue_id == dest->queue_id && source.id == dest->id)
            continue;

        ksys::MessageTransceiverBase& transceiver = mActor->getMessageTransceiver();
        transceiver.sendMessageOnProcessingThread(*accessor.getMessageTransceiverId(),
                                                  message.getType(), message.getUserData(), true);
    }

    return true;
}

}  // namespace uking::action
