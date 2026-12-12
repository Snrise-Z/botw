#pragma once

#include <heap/seadDisposer.h>

namespace ksys::act {

class LODMgr {
    SEAD_SINGLETON_DISPOSER(LODMgr)

public:
    LODMgr();

    void calc();
};

}  // namespace ksys::act
