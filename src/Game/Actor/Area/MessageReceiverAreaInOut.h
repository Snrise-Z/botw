#pragma once

#include "Game/Actor/Action/actionMessageSenderPlayerAreaInOut.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Receives messages that tell the manager which actor entered or left an area.
class MessageReceiverAreaInOut : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverAreaInOut() override = default;

    int receive(const ksys::Message& message) override;
    void resetPayload() override {}

    // 0x34: padding that makes the fields below start at 0x38 instead of reusing the base's tail
    // padding, matching the original layout.
    /* 0x34 */ u8 _34[4];
    /// Whether the actor entered (true) or left (false) the area.
    /* 0x38 */ bool mIsEnter = true;
    /// The area data copied from the message.
    /* 0x40 */ action::MessageSenderPlayerAreaInOut::MessageData mData;
    // 0x58: padding/unknown, never written by the receiver.
    /* 0x58 */ s32 _58 = 0;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverAreaInOut, 0x60);

inline int MessageReceiverAreaInOut::receive(const ksys::Message& message) {
    if (message.getType().value != action::MessageSenderPlayerAreaInOut::cMessageType)
        return false;

    auto* payload =
        static_cast<action::MessageSenderPlayerAreaInOut::Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mIsEnter = payload->entering;
    mData.messageSet = payload->data.messageSet;
    mData.link = payload->data.link;
    payload->lock.unlock();
    return true;
}

}  // namespace uking
