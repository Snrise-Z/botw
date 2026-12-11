#pragma once

#include <heap/seadDisposer.h>

namespace sead {
class Heap;
}  // namespace sead

namespace uking {

class GearMgr {
    SEAD_SINGLETON_DISPOSER(GearMgr)

    GearMgr();
    virtual ~GearMgr();

public:
    // TODO: the rest of the class layout has not been decompiled yet.
};

}  // namespace uking
