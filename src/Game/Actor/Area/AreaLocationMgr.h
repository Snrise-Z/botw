#pragma once

#include <heap/seadDisposer.h>

namespace uking {

class AreaLocationMgr {
    SEAD_SINGLETON_DISPOSER(AreaLocationMgr)

public:
    AreaLocationMgr() = default;
    virtual ~AreaLocationMgr();
};

}  // namespace uking
