#include "Game/Actor/AI/aiSeqNextMessage.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// "Next" message type that advances the sequence.
static constexpr u32 cMessageType = 0x080000a6;

// Defined in this translation unit so that it is inlined into SeqNextMessage::handleMessage_,
// like in the original.
bool MessageReceiverSeqNext::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverSeqNext::resetPayload() {}

SeqNextMessage::SeqNextMessage(const InitArg& arg) : SeqTwoAction(arg) {}

SeqNextMessage::~SeqNextMessage() = default;

bool SeqNextMessage::init_(sead::Heap* heap) {
    return SeqTwoAction::init_(heap);
}

void SeqNextMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqTwoAction::enter_(params);

    const s32 delay_max = *mDelayTimeMax_s;
    mReceiver.mReceived = false;
    mDelayTimeMin = sead::Mathi::min(delay_max, 0);
    mDelayTimeMax = sead::Mathi::max(delay_max, 0);
    mReceiver.mLink.reset();
    {
        uking::act::MessageReceiverLink& receiver = mReceiver;
        receiver.resetPayload();
    }

    s32 delay = mDelayTimeMin;
    if (mDelayTimeMax != mDelayTimeMin)
        delay += sead::GlobalRandom::instance()->getU32(mDelayTimeMax - mDelayTimeMin);
    mTimer = static_cast<f32>(delay);
    mIsWaiting = false;
}

void SeqNextMessage::calc_() {
    SeqTwoAction::calc_();

    if (mIsWaiting) {
        ksys::Timer::update(&mTimer, -1.0f);
    } else if (mReceiver.mReceived) {
        mIsWaiting = true;
    }
}

void SeqNextMessage::leave_() {
    SeqTwoAction::leave_();
}

void SeqNextMessage::loadParams_() {
    SeqTwoAction::loadParams_();
    getStaticParam(&mDelayTimeMax_s, "DelayTimeMax");
}

bool SeqNextMessage::shouldChangeToSecondAction() const {
    if (!getCurrentChild()->isChangeable())
        return false;
    return mTimer < 0.0f;
}

bool SeqNextMessage::handleMessage_(const ksys::Message& message) {
    if (!mReceiver.receive(message))
        return false;

    if (isCurrentChild("先行動"))
        return true;

    mReceiver.mReceived = false;
    mReceiver.mLink.reset();
    {
        uking::act::MessageReceiverLink& receiver = mReceiver;
        receiver.resetPayload();
    }
    return false;
}

}  // namespace uking::ai
