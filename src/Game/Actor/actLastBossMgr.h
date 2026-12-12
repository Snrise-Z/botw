#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

// The manager of the Divine Beast / Calamity Ganon boss actors. Only the singleton
// machinery has been decompiled so far; the rest of the class is still TODO.
class LastBossMgr {
    SEAD_SINGLETON_DISPOSER(LastBossMgr)

public:
    LastBossMgr();
    virtual ~LastBossMgr();

private:
    u8 _28[0x540];
};
KSYS_CHECK_SIZE_NX150(LastBossMgr, 0x568);

}  // namespace uking
