#pragma once

#include "KingSystem/Framework/frmStateMachineBase.h"

namespace ksys::frm {

template <typename T>
class StateMachine : public StateMachineBase<T> {
public:
    ~StateMachine() override = default;
};

}  // namespace ksys::frm
