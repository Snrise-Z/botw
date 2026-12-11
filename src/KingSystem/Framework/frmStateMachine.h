#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

class StateBase;

/// Interface used by a state machine to create and release its states.
class StateFactoryBase {
public:
    virtual ~StateFactoryBase() = default;

    virtual StateBase* getState(s32 id) = 0;
    virtual void releaseState(StateBase*& state) = 0;
};

template <typename T>
class StateFactory : public StateFactoryBase {
public:
    StateBase* getState(s32 id) override;
    void releaseState(StateBase*& state) override { state = nullptr; }
};

/// A state bound to a state machine.
template <typename T>
class BoundState {
public:
    virtual ~BoundState() = default;

    virtual StateBase* getState();
    virtual void changeState(StateBase* state);
    virtual void update();
    virtual void reset();

private:
    T* mOwner;          // 0x08
    StateBase* mState;  // 0x10
    StateBase* mNext;   // 0x18
};

/// Implementation shared by all state machines.
class StateMachineImpl {
public:
    void run();
    void changeState(StateBase* state);
    StateBase* getState();

    void releaseStates() {
        releaseState(mNextState);
        releaseState(mState);
    }

    void releaseState(StateBase*& state) { mFactory->releaseState(state); }

private:
    StateFactoryBase* mFactory;  // 0x00
    StateBase* mRequestedState;  // 0x08
    StateBase* mState;           // 0x10
    StateBase* mPrevState;       // 0x18
    StateBase* mNextState;       // 0x20
};
KSYS_CHECK_SIZE_NX150(StateMachineImpl, 0x28);

template <typename T>
class StateMachineBase {
public:
    virtual ~StateMachineBase() { mImpl.releaseStates(); }

private:
    StateFactory<T> mFactory;   // 0x08
    BoundState<T> mBoundState;  // 0x10
    StateMachineImpl mImpl;     // 0x30
};

template <typename T>
class StateMachine : public StateMachineBase<T> {
public:
    ~StateMachine() override = default;
};

}  // namespace ksys::frm
