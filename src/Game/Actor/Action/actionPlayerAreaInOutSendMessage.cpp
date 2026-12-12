#include "Game/Actor/Action/actionPlayerAreaInOutSendMessage.h"

#include "Game/Actor/Area/AreaLocationMgr.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

PlayerAreaInOutSendMessage::PlayerAreaInOutSendMessage(const InitArg& arg)
    : AreaInOutSendMessage(arg), mMessageSender(getActor()) {}

// NON_MATCHING: the trivial base MessageSender destructor is not re-emitted, so the vptr stores
// for the complete object, the ActorObserver base and the deleting variant are missing
// (codegen difference only).
PlayerAreaInOutSendMessage::~PlayerAreaInOutSendMessage() = default;

bool PlayerAreaInOutSendMessage::init_(sead::Heap* heap) {
    if (!AreaInOutSendMessage::init_(heap))
        return false;

    MessageSenderPlayerAreaInOut::MessageData data;
    data.link.acquire(getActor(), false);

    switch (*mMessageSet_s) {
    case 0:
        data.messageSet = 0;
        break;
    case 1:
        data.messageSet = 1;
        break;
    case 2:
        data.messageSet = 2;
        break;
    case 3:
        data.messageSet = 3;
        break;
    case 4:
        data.messageSet = 5;
        break;
    case 5:
        data.messageSet = 6;
        break;
    case 6:
        data.messageSet = 7;
        break;
    case 7:
        data.messageSet = 8;
        break;
    default:
        break;
    }

    MessageSenderPlayerAreaInOut::Payload& payload = mMessageSender.mPayload;
    payload.lock.lock();
    payload.entering = true;
    payload.data.set(data);
    payload.lock.unlock();
    return true;
}

void PlayerAreaInOutSendMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaInOutSendMessage::enter_(params);
}

void PlayerAreaInOutSendMessage::leave_() {
    AreaInOutSendMessage::leave_();
}

void PlayerAreaInOutSendMessage::loadParams_() {
    AreaInOutSendMessage::loadParams_();
    getStaticParam(&mMessageSet_s, "MessageSet");
}

void PlayerAreaInOutSendMessage::onActorEnter(ksys::act::ActorLinkConstDataAccess* accessor) {
    MessageSenderPlayerAreaInOut::Payload& payload = mMessageSender.mPayload;
    payload.lock.lock();
    payload.entering = true;
    payload.lock.unlock();

    mMessageSender.sendMessage(*AreaLocationMgr::instance()->getMessageTransceiverId(), true);
}

// NON_MATCHING: register allocation - the sender pointer is kept in a callee-saved register while
// clang keeps the object pointer instead; the logic is identical.
void PlayerAreaInOutSendMessage::onActorLeave(ksys::act::ActorLinkConstDataAccess* accessor) {
    MessageSenderPlayerAreaInOut::Payload& payload = mMessageSender.mPayload;
    payload.lock.lock();
    payload.entering = false;
    payload.lock.unlock();

    if (isActorDeletedOrDeleting())
        return;

    mMessageSender.sendMessage(*AreaLocationMgr::instance()->getMessageTransceiverId(), true);
}

bool PlayerAreaInOutSendMessage::isIgnoredActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    return !ksys::act::isPlayerProfile(*accessor);
}

void PlayerAreaInOutSendMessage::calc_() {
    AreaInOutSendMessage::calc_();
}

// The MessageSenderPlayerAreaInOut destructor is defined in this file so that clang can inline it
// into ~PlayerAreaInOutSendMessage, like in the original.

// NON_MATCHING: the trivial base MessageSender destructor is not re-emitted, so the vptr store
// before it is missing (codegen difference only).
MessageSenderPlayerAreaInOut::~MessageSenderPlayerAreaInOut() {}

void* MessageSenderPlayerAreaInOut::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
