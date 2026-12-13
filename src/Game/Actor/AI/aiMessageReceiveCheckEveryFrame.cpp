#include "Game/Actor/AI/aiMessageReceiveCheckEveryFrame.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// "Something was heard" message handled while the message type parameter is zero.
static constexpr u32 cMessageType = 0x03000009;

MessageReceiveCheckEveryFrame::MessageReceiveCheckEveryFrame(const InitArg& arg)
    : MessageReceiveCheckBasic(arg) {}

MessageReceiveCheckEveryFrame::~MessageReceiveCheckEveryFrame() = default;

bool MessageReceiveCheckEveryFrame::init_(sead::Heap* heap) {
    return MessageReceiveCheckBasic::init_(heap);
}

void MessageReceiveCheckEveryFrame::enter_(ksys::act::ai::InlineParamPack* params) {
    MessageReceiveCheckBasic::enter_(params);
}

void MessageReceiveCheckEveryFrame::calc_() {
    MessageReceiveCheckBasic::calc_();
    resetMessageReceived();
}

void MessageReceiveCheckEveryFrame::leave_() {
    MessageReceiveCheckBasic::leave_();
}

bool MessageReceiveCheckEveryFrame::shouldTurnOff() const {
    return !isMessageReceived();
}

bool MessageReceiveCheckEveryFrame::handleMessage_(const ksys::Message& message) {
    if (*mMsgType_s != 0)
        return false;

    if (message.getType().value == cMessageType) {
        mMessageReceived = true;
        return true;
    }

    return false;
}

void MessageReceiveCheckEveryFrame::loadParams_() {
    MessageReceiveCheckBasic::loadParams_();
    getStaticParam(&mMsgType_s, "MsgType");
}

}  // namespace uking::ai
