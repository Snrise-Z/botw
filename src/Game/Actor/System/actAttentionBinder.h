#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Base class for AI "attention binder" objects that respond to a specific
/// attention-related message from another actor.
class AttentionBinder : public MessageReceiverLink {
public:
    AttentionBinder() = default;

    /// Creates a binder that accepts the given action code instead of waiting for
    /// selectActionCodeFromClients() to pick one.
    explicit AttentionBinder(ksys::act::AttActionCode action_code) : mActionCode(action_code) {}

    ~AttentionBinder() override = default;

    int receive(const ksys::Message& message) override;
    void resetPayload() override;

    /// Copies the message's sender link and marks the binder as attending if the message is one
    /// of the player attention messages, regardless of the currently selected action code.
    bool receiveAnyPlayerAttentionMessageMaybe(const ksys::Message& message);

    /// Replaces the pending action code with the action code of the given actor's first enabled
    /// attention client whose action code is an interaction the binder can handle. Does nothing
    /// if an action code was already selected.
    void selectActionCodeFromClients(ksys::act::Actor* actor);

    ksys::act::AttActionCode getActionCode() const { return mActionCode; }
    void setActionCode(ksys::act::AttActionCode action_code) { mActionCode = action_code; }

    /// The value that was received with the attention message; 1 while attending.
    u8 getAttendingState() const { return mIsAttending; }

protected:
    /// The action code that receive() accepts; Dummy until one is selected from a client.
    /* 0x34 */ ksys::act::AttActionCode mActionCode = ksys::act::AttActionCode::Dummy;
    /// The value that was received with the attention message; 1 while attending.
    /* 0x38 */ u8 mIsAttending{};
};
KSYS_CHECK_SIZE_NX150(AttentionBinder, 0x40);

}  // namespace uking::act
