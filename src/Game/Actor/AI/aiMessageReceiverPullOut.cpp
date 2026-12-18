#include "Game/Actor/AI/aiMessageReceiverPullOut.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/System/actLockedProcLink.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// "Pull out" message type, sent by action::MessageSenderPullOut.
static constexpr u32 cMessageType = 0x0800001b;

MessageReceiverPullOut::MessageReceiverPullOut() {
    constructLockedProcLink(mTargetLink.data());
}

MessageReceiverPullOut::~MessageReceiverPullOut() {
    mTargetLink.destruct();
}

bool MessageReceiverPullOut::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<act::LockedProcLink*>(message.getUserData());
    if (!payload)
        return false;

    copyLockedProcLink(*payload, mTargetLink.data()->mLink);

    // The link only accepts actors, so the payload's proc has to be of that runtime type.
    auto* actor = sead::DynamicCast<ksys::act::Actor>(payload->mLink.getProc(nullptr, nullptr));
    mLink.acquire(actor, false);

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
