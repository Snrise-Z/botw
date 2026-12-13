#pragma once

#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"

namespace ksys::evt {

/// Interface that receives the event start/ack messages that are handled by Manager.
class IEventCallback {
public:
    virtual ~IEventCallback() = default;

    virtual void handleAck(const ksys::MessageAck& ack) = 0;
    virtual int handleMessage(const ksys::Message& message) = 0;
};

}  // namespace ksys::evt
