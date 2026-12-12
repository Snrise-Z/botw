#pragma once

#include "KingSystem/Framework/frmStateMachineBase.h"
#include "KingSystem/Utils/Thread/MessageReceiver.h"

namespace ksys::frm {

/// A state machine that forwards received messages to its current state.
template <typename T>
class MessageReceivingStateMachine : public StateMachineBase<T>, public MessageReceiver {
public:
    ~MessageReceivingStateMachine() override;

    int receive(const Message& message) override;
    void receive(const MessageAck& ack) override;
};

}  // namespace ksys::frm
