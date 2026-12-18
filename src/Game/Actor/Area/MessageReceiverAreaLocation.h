#pragma once

#include "Game/Actor/Area/AreaLocationInfo.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking {

/// Receives messages that tell the manager whether the player entered or left a named location.
class MessageReceiverAreaLocation : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverAreaLocation() override = default;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}

    // 0x34: unreferenced; reserves the base's tail padding so that mIsEnter keeps the original
    // offset 0x38 instead of moving up to 0x34.
    /* 0x34 */ u8 _34[4];
    /// Whether the player entered (true) or left (false) the location.
    /* 0x38 */ bool mIsEnter = true;
    /// The location data copied from the message.
    /* 0x40 */ AreaLocationInfo mInfo;
    /// Zero-initialised by the constructor, but never read by decompiled code.
    /* 0x170 */ u32 mReserved = 0;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverAreaLocation, 0x178);

}  // namespace uking
