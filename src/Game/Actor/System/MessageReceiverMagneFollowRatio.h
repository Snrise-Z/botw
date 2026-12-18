#pragma once

#include <basis/seadTypes.h>

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking {

/// Receiver for the message that carries the magnet follow ratio.
class MessageReceiverMagneFollowRatio : public act::MessageReceiverLink {
public:
    MessageReceiverMagneFollowRatio();
    ~MessageReceiverMagneFollowRatio() override;
    bool receive(const ksys::Message& message) override;

    f32 getFollowRatio() const { return mFollowRatio; }

private:
    /* 0x34 */ f32 mFollowRatio;
};

}  // namespace uking
