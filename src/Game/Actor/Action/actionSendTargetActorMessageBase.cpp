#include "Game/Actor/Action/actionSendTargetActorMessageBase.h"

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

SendTargetActorMessageBase::SendTargetActorMessageBase(const InitArg& arg) : SendMessage(arg) {}

SendTargetActorMessageBase::~SendTargetActorMessageBase() = default;

bool SendTargetActorMessageBase::init_(sead::Heap* heap) {
    return SendMessage::init_(heap);
}

void SendTargetActorMessageBase::enter_(ksys::act::ai::InlineParamPack* params) {
    SendMessage::enter_(params);
}

void SendTargetActorMessageBase::leave_() {
    SendMessage::leave_();
}

void SendTargetActorMessageBase::loadParams_() {
    SendMessage::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void SendTargetActorMessageBase::calc_() {
    SendMessage::calc_();
}

void SendTargetActorMessageBase::doSendMessage() {
    auto* sender = getMessageSender();
    if (!sender)
        return;

    prepareMessageUserData();
    sender->sendMessageToProcLink(mTargetActor_d, true);
}

void SendTargetActorMessageBase::prepareMessageUserData() {}

uking::act::MessageSender* SendTargetActorMessageBase::getMessageSender() {
    return nullptr;
}

}  // namespace uking::action
