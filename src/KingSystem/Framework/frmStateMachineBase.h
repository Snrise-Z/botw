#pragma once

#include "KingSystem/Framework/frmBoundState.h"
#include "KingSystem/Framework/frmStateFactory.h"
#include "KingSystem/Framework/frmStateMachineImpl.h"

namespace ksys::frm {

template <typename T>
class StateMachineBase {
public:
    explicit StateMachineBase(T* owner) : mBoundState(owner), mImpl(&mFactory, &sNullState) {}
    virtual ~StateMachineBase() { mImpl.releaseStates(); }

    /// Runs the current state.
    void run() { mImpl.run(); }

    /// Queues a state change.
    void changeState(StateBase* state) { mImpl.changeState(state); }

    /// Returns the current state of the state machine.
    StateBase* getState() { return mImpl.getState(); }

    /// Directly installs @a state as the current state, bypassing the transition logic.
    void setInitialState(StateBase* state) { mImpl.setInitialState(state); }

    /// Creates the state that was requested through the state factory and makes it the current
    /// one.
    virtual void replaceState() { mImpl.replaceState(); }

protected:
    StateFactory<T> mFactory;   // 0x08
    BoundState<T> mBoundState;  // 0x10
    StateMachineImpl mImpl;     // 0x30
};

}  // namespace ksys::frm
