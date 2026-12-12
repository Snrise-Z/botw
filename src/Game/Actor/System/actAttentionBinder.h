#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"

namespace uking::act {

/// Base class for AI "attention binder" objects that respond to a specific
/// attention-related message from another actor.
class AttentionBinder : public MessageReceiverLink {
public:
    ~AttentionBinder() override = default;

    int receive(const ksys::Message& message) override;
    void resetPayload() override;

protected:
    /* 0x34 */ int mActionCode{};
    /* 0x38 */ bool mIsAttending{};
};

}  // namespace uking::act
