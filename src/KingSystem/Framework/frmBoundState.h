#pragma once

#include "KingSystem/Framework/frmState.h"

namespace ksys::frm {

/// A state bound to a state machine.
template <typename T>
class BoundState {
public:
    explicit BoundState(T* owner) : mOwner(owner), mState(nullptr), mCount(0) {}
    virtual ~BoundState() = default;

    virtual StateBase* getState();
    virtual void changeState(StateBase* state);
    virtual void update();
    virtual void reset();

private:
    T* mOwner;          // 0x08
    StateBase* mState;  // 0x10
    s32 mCount;         // 0x18
};

}  // namespace ksys::frm
