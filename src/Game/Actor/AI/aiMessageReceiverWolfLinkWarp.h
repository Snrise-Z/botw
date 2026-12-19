#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the wolf-link warp message (0x080000a8). The payload carries the warp type.
class MessageReceiverWolfLinkWarp : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverWolfLinkWarp() override;

    bool receive(const ksys::Message& message) override;

    struct Payload {
        /* 0x00 */ s32 warpType;
    };

    /* 0x34 */ s32 mWarpType{};
};
KSYS_CHECK_SIZE_NX150(MessageReceiverWolfLinkWarp, 0x38);

}  // namespace uking::ai
