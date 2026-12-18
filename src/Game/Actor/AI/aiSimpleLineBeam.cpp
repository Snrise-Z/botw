#include "Game/Actor/AI/aiSimpleLineBeam.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message types handled by the beam receivers.
static constexpr u32 cBeamStartMessageType = 0x08000038;
static constexpr u32 cBeamStopMessageType = 0x08000039;

MessageReceiverBeamStart::~MessageReceiverBeamStart() = default;

bool MessageReceiverBeamStart::receive(const ksys::Message& message) {
    if (message.getType().value != cBeamStartMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverBeamStart::resetPayload() {}

MessageReceiverBeamStop::~MessageReceiverBeamStop() = default;

bool MessageReceiverBeamStop::receive(const ksys::Message& message) {
    if (message.getType().value != cBeamStopMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverBeamStop::resetPayload() {}

SimpleLineBeam::SimpleLineBeam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SimpleLineBeam::~SimpleLineBeam() = default;

bool SimpleLineBeam::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SimpleLineBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags = Flag::None;
    changeChild("攻撃", nullptr);
}

void SimpleLineBeam::calc_() {
    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;

    if (isCurrentChild("攻撃")) {
        if (mFlags.isOn(Flag::BeamStop))
            changeChild("待機", nullptr);
    } else if (mFlags.isOn(Flag::BeamStart)) {
        changeChild("攻撃", nullptr);
    }
}

void SimpleLineBeam::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SimpleLineBeam::loadParams_() {}

// NON_MATCHING: pure codegen difference. The compiler hoists the address of the receiver whose
// payload is reset and keeps it live across the source copy instead of recomputing it at the
// call; the message handling logic and all calls are identical.
bool SimpleLineBeam::handleMessage_(const ksys::Message& message) {
    Flag flag;
    if (mBeamStopReceiver.receive(message)) {
        mBeamStopReceiver.mReceived = false;
        mBeamStopReceiver.mLink.reset();
        {
            uking::act::MessageReceiverLink& receiver = mBeamStopReceiver;
            receiver.resetPayload();
        }
        flag = Flag::BeamStop;
    } else if (mBeamStartReceiver.receive(message)) {
        mBeamStartReceiver.mReceived = false;
        mBeamStartReceiver.mLink.reset();
        {
            uking::act::MessageReceiverLink& receiver = mBeamStartReceiver;
            receiver.resetPayload();
        }
        flag = Flag::BeamStart;
    } else {
        return false;
    }

    mFlags.reset(Flag::BeamStart);
    mFlags.reset(Flag::BeamStop);
    mFlags.set(flag);
    return true;
}

}  // namespace uking::ai
