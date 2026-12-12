#pragma once

#include <heap/seadDisposer.h>

namespace ksys::frm {

class MCMgr {
    SEAD_SINGLETON_DISPOSER(MCMgr)

public:
    MCMgr();
    virtual void calcFromGsysSystemTask();
    virtual ~MCMgr();
};

}  // namespace ksys::frm
