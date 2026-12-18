#include "Game/Actor/Area/MessageReceiverAreaLocation.h"

#include "Game/Actor/Action/actionAreaLocationInfo.h"
#include "Game/Actor/Action/actionMessageSenderPlayerAreaInOut.h"
#include "Game/Actor/Area/AreaLocationInfo.h"
#include "Game/Actor/Area/MessageReceiverAreaInOut.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking {

// NON_MATCHING: clang assigns the source and destination pointers to different registers and
// computes the operands of the BaseProcLink assignment in a different order; the copied values
// are identical.
void copyAreaLocationMessageInfoMaybe(AreaLocationInfo& dest, const AreaLocationInfo& src) {
    dest.mName = src.mName;
    dest.mPriority = src.mPriority;
    dest.mType = src.mType;
    dest.mLink = src.mLink;
}

// NON_MATCHING: the two operand address computations for the BaseProcLink assignment are
// scheduled in the opposite order; the copied values are identical.
bool MessageReceiverAreaLocation::receive(const ksys::Message& message) {
    if (message.getType().value != action::AreaLocationInfo::cMessageType)
        return false;

    auto* payload = static_cast<action::AreaLocationInfo::Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mIsEnter = payload->entering;
    copyAreaLocationMessageInfoMaybe(mInfo, payload->info);
    payload->lock.unlock();
    return true;
}

}  // namespace uking

namespace uking::action {

void MessageSenderPlayerAreaInOut::MessageData::set(const MessageData& other) {
    messageSet = other.messageSet;
    link = other.link;
}

}  // namespace uking::action

namespace uking {

// NON_MATCHING: the destination link address is materialised in a temporary and copied into the
// argument register instead of being formed directly; the copied values are identical.
bool MessageReceiverAreaInOut::receive(const ksys::Message& message) {
    if (message.getType().value != action::MessageSenderPlayerAreaInOut::cMessageType)
        return false;

    auto* payload =
        static_cast<action::MessageSenderPlayerAreaInOut::Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mIsEnter = payload->entering;
    mData.set(payload->data);
    payload->lock.unlock();
    return true;
}

}  // namespace uking
