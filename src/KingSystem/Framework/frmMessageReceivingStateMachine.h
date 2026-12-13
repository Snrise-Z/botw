#pragma once

#include "KingSystem/Framework/frmStateMachine.h"
#include "KingSystem/Utils/Thread/MessageReceiver.h"

namespace ksys::frm {

/// A state machine that forwards received messages to its current state.
template <typename T>
class MessageReceivingStateMachine : public StateMachine<T>, public MessageReceiver {
public:
    explicit MessageReceivingStateMachine(T* owner) : StateMachine<T>(owner) {}
    ~MessageReceivingStateMachine() override = default;

    int receive(const Message& message) override;
    void receive(const MessageAck& ack) override;
};

}  // namespace ksys::frm
