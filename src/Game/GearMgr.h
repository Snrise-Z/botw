#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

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

private:
    u8 _28[0x10e0];
};
KSYS_CHECK_SIZE_NX150(GearMgr, 0x1108);

}  // namespace uking
