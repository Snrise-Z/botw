#pragma once

#include <heap/seadDisposer.h>

namespace uking {

class MotorcycleMgr {
    SEAD_SINGLETON_DISPOSER(MotorcycleMgr)

public:
    virtual ~MotorcycleMgr();
};

}  // namespace uking
