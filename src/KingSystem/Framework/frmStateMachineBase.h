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

protected:
    StateFactory<T> mFactory;   // 0x08
    BoundState<T> mBoundState;  // 0x10
    StateMachineImpl mImpl;     // 0x30
};

}  // namespace ksys::frm
