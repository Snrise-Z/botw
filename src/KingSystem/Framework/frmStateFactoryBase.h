#pragma once

#include <basis/seadTypes.h>

namespace ksys::frm {

class StateBase;

/// Interface used by a state machine to create and release its states.
class StateFactoryBase {
public:
    virtual ~StateFactoryBase() = default;

    virtual StateBase* getState(StateBase* requestedState) = 0;
    virtual void releaseState(StateBase*& state) = 0;
};

}  // namespace ksys::frm
