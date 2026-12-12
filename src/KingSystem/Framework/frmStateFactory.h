#pragma once

#include "KingSystem/Framework/frmStateFactoryBase.h"

namespace ksys::frm {

template <typename T>
class StateFactory : public StateFactoryBase {
public:
    ~StateFactory() override = default;

    StateBase* getState(s32 id) override;
    void releaseState(StateBase*& state) override { state = nullptr; }
};

}  // namespace ksys::frm
