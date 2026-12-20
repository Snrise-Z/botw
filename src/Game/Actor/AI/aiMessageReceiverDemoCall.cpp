#define MESSAGE_RECEIVER_DEMO_CALL_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/AI/aiMessageReceiverDemoCall.h"

#include "Game/Actor/System/actLockedProcLink.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

MessageReceiverDemoCall::~MessageReceiverDemoCall() = default;

bool MessageReceiverDemoCall::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<uking::act::LockedProcLink*>(message.getUserData());
    if (!payload)
        return false;

    auto* actor = sead::DynamicCast<ksys::act::Actor>(payload->mLink.getProc(nullptr, nullptr));
    mLink.acquire(actor, false);

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
