#pragma once

#include <heap/seadDisposer.h>

namespace ksys::frm {

class DebugStatusMgr {
    SEAD_SINGLETON_DISPOSER(DebugStatusMgr)

    DebugStatusMgr();
};

}  // namespace ksys::frm
