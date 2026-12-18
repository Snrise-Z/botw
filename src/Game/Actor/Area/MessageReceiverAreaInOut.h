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

    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    // 0x34: unreferenced; reserves the base's tail padding so that mIsEnter keeps the original
    // offset 0x38 instead of moving up to 0x34.
    /* 0x34 */ u8 _34[4];
    /// Whether the actor entered (true) or left (false) the area.
    /* 0x38 */ bool mIsEnter = true;
    /// The area data copied from the message.
    /* 0x40 */ action::MessageSenderPlayerAreaInOut::MessageData mData;
    /// Zero-initialised by the constructor, but never read by decompiled code.
    /* 0x58 */ u32 mReserved = 0;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverAreaInOut, 0x60);

}  // namespace uking
