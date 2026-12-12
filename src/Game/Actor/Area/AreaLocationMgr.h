#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

namespace uking {

class AreaLocationMgr {
    SEAD_SINGLETON_DISPOSER(AreaLocationMgr)

public:
    AreaLocationMgr() = default;
    virtual ~AreaLocationMgr();

    // Fields between the singleton disposer and the location name have not been decompiled yet.
    u8 _28[0x10];

    sead::FixedSafeString<256> mCurrentLocationName;  // 0x38
};

}  // namespace uking
