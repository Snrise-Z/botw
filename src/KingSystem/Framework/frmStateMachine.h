#pragma once

#include "KingSystem/Framework/frmStateMachineBase.h"

namespace ksys::frm {

template <typename T>
class StateMachine : public StateMachineBase<T> {
public:
    explicit StateMachine(T* owner) : StateMachineBase<T>(owner) {}
    ~StateMachine() override = default;
};

}  // namespace ksys::frm
