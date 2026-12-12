#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

class MCMgr {
    SEAD_SINGLETON_DISPOSER(MCMgr)

public:
    MCMgr();
    virtual void calcFromGsysSystemTask();
    virtual ~MCMgr();

private:
    // TODO: the rest of the class layout has not been decompiled yet.
    u8 _28[0x1c50 - 0x28];
};
KSYS_CHECK_SIZE_NX150(MCMgr, 0x1c50);

}  // namespace ksys::frm
