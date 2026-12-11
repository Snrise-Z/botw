#pragma once

#include <heap/seadDisposer.h>

namespace sead {
class Heap;
}  // namespace sead

namespace uking {

class AmiiboMgr {
    SEAD_SINGLETON_DISPOSER(AmiiboMgr)

    AmiiboMgr();
    virtual ~AmiiboMgr();

public:
    void init(sead::Heap* heap);

    // TODO: the rest of the class layout has not been decompiled yet.
};

}  // namespace uking
