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

    virtual void enter(void* owner = nullptr) {}
    virtual void run(void* owner = nullptr) {}
    virtual void leave(void* owner = nullptr) {}

    virtual bool shouldProcessMessage(void* owner, const Message& message) { return false; }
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

/// Counter used to assign each state a unique id.
extern s32 sNextStateId;

/// A state that forwards its callbacks to member functions of the state machine's owner.
template <typename T>
class State : public StateBase {
public:
    using Callback = void (T::*)();
    using MessageCallback = bool (T::*)(const Message&);

    State(const char* name, Callback enter, Callback run, Callback leave, MessageCallback message)
        : StateBase(++sNextStateId, name), mEnter(enter), mRun(run), mLeave(leave),
          mMessage(message), mSubState(&sNullState) {}

    ~State() override = default;

    s32 getId() const override {
        if (mSubState->getId() != -1)
            return mSubState->getId();
        return StateBase::getId();
    }

    void enter(void* owner) override { (static_cast<T*>(owner)->*mEnter)(); }
    void run(void* owner) override { (static_cast<T*>(owner)->*mRun)(); }
    void leave(void* owner) override { (static_cast<T*>(owner)->*mLeave)(); }

    bool shouldProcessMessage(void* owner, const Message& message) override {
        return (static_cast<T*>(owner)->*mMessage)(message);
    }

private:
    Callback mEnter;           // 0x18
    Callback mRun;             // 0x28
    Callback mLeave;           // 0x38
    MessageCallback mMessage;  // 0x48
    StateBase* mSubState;      // 0x58
};

}  // namespace ksys::frm
