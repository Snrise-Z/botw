#pragma once

#include <heap/seadDisposer.h>

namespace uking {

// The manager of the Divine Beast / Calamity Ganon boss actors. Only the singleton
// machinery has been decompiled so far; the rest of the class is still TODO.
class LastBossMgr {
    SEAD_SINGLETON_DISPOSER(LastBossMgr)

public:
    LastBossMgr();
    virtual ~LastBossMgr();
};

}  // namespace uking
