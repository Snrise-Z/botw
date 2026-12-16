#pragma once

#include <basis/seadTypes.h>

#include "Game/Actor/Area/AreaLocationInfo.h"
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking {
class MessageReceiverAreaLocation;
}

namespace uking::action {

class AreaLocation;

/// Message sender used by AreaLocation to announce that the player is in a named area.
class AreaLocationInfo : public uking::act::MessageSender {
public:
    explicit AreaLocationInfo(ksys::act::Actor* actor);
    ~AreaLocationInfo() override;

    void* getUserData() override;

private:
    friend class AreaLocation;
    friend class uking::MessageReceiverAreaLocation;

    static constexpr u32 cMessageType = 0x08000082;

    /// The data that is attached to outgoing messages.
    struct Payload {
        /// Whether the player is entering (true) or leaving (false) the area.
        bool entering = true;
        // 0x08
        uking::AreaLocationInfo info;
        // 0x138: protects the payload against concurrent access from the message thread.
        uking::act::SpinLock lock;
    };

    // 0x18
    Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(AreaLocationInfo, 0x158);

}  // namespace uking::action
