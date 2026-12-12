#pragma once

#include "KingSystem/Framework/frmStateFactoryBase.h"

namespace ksys::frm {

template <typename T>
class StateFactory : public StateFactoryBase {
public:
    ~StateFactory() override = default;

    StateBase* getState(StateBase* requestedState) override;
    void releaseState(StateBase*& state) override { state = nullptr; }
};

}  // namespace ksys::frm
