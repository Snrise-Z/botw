#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Framework/frmStateMachine.h"

namespace uking {

// TODO: Incomplete; only the state machine wrapper is decompiled so far.
class Title {
public:
    class StateMachine {
    public:
        virtual ~StateMachine();

    private:
        ksys::frm::StateMachine<Title> mStateMachine;  // 0x08
    };
};

}  // namespace uking
