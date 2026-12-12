#include "Game/Actor/AI/aiMessageReceiveCheck.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type handled by the base class's message check.
static constexpr u32 cBasicMessageType = 0x08000004;
// Message type that tells the receive-check AI that an actor wants to be registered.
static constexpr u32 cMessageType = 0x08000045;

MessageReceiveCheck::MessageReceiveCheck(const InitArg& arg)
    : MessageReceiveCheckBasic(arg), mSender(*getActor()) {}

MessageReceiveCheck::~MessageReceiveCheck() = default;

bool MessageReceiveCheck::init_(sead::Heap* heap) {
    return MessageReceiveCheckBasic::init_(heap);
}

// NON_MATCHING: the sender address is materialised before the spin lock is taken instead of
// between the lock and the send; codegen only.
void MessageReceiveCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!handlePendingChildChange()) {
        ksys::act::Actor* actor = getActor();
        mSender.mPayload.lock.lock();
        mSender.mPayload.link.acquire(actor, false);
        mSender.mPayload.lock.unlock();
        sendMessageToRegistedBroadCastTag(actor, &mSender, nullptr);
        changeToOffChild();
    }
    mFlags.set(Flag::Changeable);
}

void MessageReceiveCheck::calc_() {
    MessageReceiveCheckBasic::calc_();
}

void MessageReceiveCheck::leave_() {
    MessageReceiveCheckBasic::leave_();
}

bool MessageReceiveCheck::isMessageReceived() const {
    if (*mMsgType_s == 0)
        return mReceiver.mReceived;
    else if (*mMsgType_s == 1)
        return mMessageReceived;
    else
        return false;
}

// NON_MATCHING: clang devirtualises the resetPayload call to a direct call instead of dispatching
// through the receiver's vtable; codegen only.
void MessageReceiveCheck::resetMessageReceived() {
    mReceiver.mReceived = false;
    mReceiver.mLink.reset();
    mReceiver.resetPayload();
    mMessageReceived = false;
}

bool MessageReceiveCheck::handleMessage_(const ksys::Message& message) {
    if (*mMsgType_s == 0) {
        if (message.getType().value == cMessageType) {
            mReceiver.mReceived = true;
            mReceiver.mSource = message.getSource();
            return true;
        }
    } else if (*mMsgType_s == 1) {
        if (message.getType().value == cBasicMessageType) {
            mMessageReceived = true;
            return true;
        }
    }

    return false;
}

void MessageReceiveCheck::handlePendingChildChange_() {
    changeChild(mPendingChildIdx);
}

void MessageReceiveCheck::loadParams_() {
    MessageReceiveCheckBasic::loadParams_();
    getStaticParam(&mMsgType_s, "MsgType");
}

}  // namespace uking::ai
