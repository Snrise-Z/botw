#pragma once

#include <heap/seadDisposer.h>

namespace uking {

class AmiiboMgr {
    SEAD_SINGLETON_DISPOSER(AmiiboMgr)

    AmiiboMgr();
    virtual ~AmiiboMgr();

public:
    static void init();

    // TODO: the rest of the class layout has not been decompiled yet.
};

}  // namespace uking
