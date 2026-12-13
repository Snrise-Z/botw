#include "Game/Actor/Action/actionSendMessageBroadCast.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

// TODO: give these message types proper names once their senders are decompiled.
static constexpr u32 cBasicMessageType = 0x08000004;
static constexpr u32 cBroadCastMessageType = 0x08000046;

SendMessageBroadCast::SendMessageBroadCast(const InitArg& arg)
    : SendMessage(arg), mSender(*getActor()) {}

SendMessageBroadCast::~SendMessageBroadCast() = default;

bool SendMessageBroadCast::init_(sead::Heap* heap) {
    return SendMessage::init_(heap);
}

void SendMessageBroadCast::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();
    mSender.mPayload.lock.lock();
    mSender.mPayload.link.acquire(actor, false);
    mSender.mPayload.lock.unlock();

    uking::ai::sendMessageToRegistedBroadCastTag(actor, &mSender, &mRegistLink);
    SendMessage::enter_(params);
}

void SendMessageBroadCast::leave_() {
    SendMessage::leave_();
}

void SendMessageBroadCast::loadParams_() {
    SendMessage::loadParams_();
    getStaticParam(&mMsgType_s, "MsgType");
}

void SendMessageBroadCast::calc_() {
    SendMessage::calc_();

    if (*mSendTiming_s != 1)
        return;

    ksys::act::Actor* actor = getActor();
    if (mRegistLink.hasProc())
        return;

    uking::ai::sendMessageToRegistedBroadCastTag(actor, &mSender, &mRegistLink);
}

// NON_MATCHING: the compiler places the MessageType temporary in a different stack slot; message
// selection, checks and calls are identical. Codegen only.
void SendMessageBroadCast::doSendMessage() {
    ksys::act::Actor* actor = getActor();

    const auto send = [&](u32 message_type) {
        if (!mRegistLink.hasProc())
            return;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mRegistLink, &accessor);
        if (!accessor.hasProc())
            return;

        actor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                ksys::MessageType(message_type), nullptr, true);
    };

    switch (*mMsgType_s) {
    case 0:
        send(cBasicMessageType);
        break;
    case 2:
        send(cBroadCastMessageType);
        break;
    default:
        break;
    }
}

}  // namespace uking::action
