#include "Game/Actor/AI/aiMessageReceiveCheckBasic.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type that is treated as "something was heard" by this check.
static constexpr u32 cMessageType = 0x08000004;

MessageReceiveCheckBasic::MessageReceiveCheckBasic(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

MessageReceiveCheckBasic::~MessageReceiveCheckBasic() = default;

bool MessageReceiveCheckBasic::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void MessageReceiveCheckBasic::enter_(ksys::act::ai::InlineParamPack* params) {
    resetMessageReceived();
    changeChild("オフ");
    mFlags.set(Flag::Changeable);
}

void MessageReceiveCheckBasic::changeToOffChild() {
    resetMessageReceived();
    changeChild("オフ");
}

void MessageReceiveCheckBasic::calc_() {
    if (isCurrentChild("オフ")) {
        if (isMessageReceived()) {
            resetMessageReceived();
            changeChild("オン");
        }
    } else if (isCurrentChild("オン")) {
        if (shouldTurnOff()) {
            resetMessageReceived();
            changeChild("オフ");
        }
    }
}

bool MessageReceiveCheckBasic::isMessageReceived() const {
    return mMessageReceived;
}

bool MessageReceiveCheckBasic::shouldTurnOff() const {
    auto* child = getCurrentChild();
    return child->isFinished() || child->isFailed();
}

void MessageReceiveCheckBasic::resetMessageReceived() {
    mMessageReceived = false;
}

bool MessageReceiveCheckBasic::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cMessageType) {
        mMessageReceived = true;
        return true;
    }

    return false;
}

void MessageReceiveCheckBasic::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MessageReceiveCheckBasic::loadParams_() {}

}  // namespace uking::ai
