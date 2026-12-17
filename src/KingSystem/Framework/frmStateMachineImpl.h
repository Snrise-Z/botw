#pragma once

#include "KingSystem/Framework/frmState.h"
#include "KingSystem/Framework/frmStateFactoryBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

class StateBase;
template <typename T>
class MessageReceivingStateMachine;

/// Implementation shared by all state machines.
class StateMachineImpl {
public:
    StateMachineImpl(StateFactoryBase* factory, StateBase* initialState);

    void run();
    void changeState(StateBase* state);
    StateBase* getState();

    /// Directly installs @a state as the current state, bypassing the transition logic. Used to
    /// put a freshly initialized object into its initial state.
    void setInitialState(StateBase* state) {
        mState = mFactory->getState(state);
        mState->getName();
    }

    /// Creates the state that a queued state change asked for, if there is one.
    void replaceState() {
        if (!mRequestedState)
            return;

        mState = mFactory->getState(mRequestedState);
        mState->getName();
        mRequestedState = nullptr;
    }

    void releaseStates() {
        releaseState(mNextState);
        releaseState(mState);
    }

    void releaseState(StateBase*& state) { mFactory->releaseState(state); }

    template <typename T>
    friend class MessageReceivingStateMachine;

private:
    StateFactoryBase* mFactory;  // 0x00
    StateBase* mRequestedState;  // 0x08
    StateBase* mState;           // 0x10
    StateBase* mPrevState;       // 0x18
    StateBase* mNextState;       // 0x20
};
KSYS_CHECK_SIZE_NX150(StateMachineImpl, 0x28);

}  // namespace ksys::frm
