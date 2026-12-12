#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
class MessageAck;
}  // namespace ksys

namespace ksys::frm {

class StateMachineImpl;

class StateBase {
public:
    StateBase() = default;
    StateBase(s32 id, const char* name) : mId(id), mName(name) {}
    virtual ~StateBase() = default;

    virtual s32 getId() const { return mId; }
    virtual const char* getName() const { return mName; }

    virtual void enter() {}
    virtual void run() {}
    virtual void leave() {}

    virtual bool shouldProcessMessage(const Message& message) { return false; }
    virtual s32 processMessage(const Message& message) { return 0; }
    virtual void processMessageAck(const MessageAck& ack) {}

private:
    friend class StateMachineImpl;

    s32 mId = 0;                  // 0x08
    const char* mName = nullptr;  // 0x10
};
KSYS_CHECK_SIZE_NX150(StateBase, 0x18);

/// A shared state returned when a state machine has no active state.
extern StateBase sNullState;

template <typename T>
class State : public StateBase {
public:
    ~State() override = default;
};

}  // namespace ksys::frm
