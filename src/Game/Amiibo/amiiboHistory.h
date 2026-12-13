#pragma once

#include <basis/seadTypes.h>
#include <prim/seadMemUtil.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking {

/// The amiibo data an actor copies from AmiiboMgr before registering an amiibo use. The history
/// entries themselves have not been decompiled yet, so only the trailing name string is modelled.
class AmiiboHistory {
public:
    AmiiboHistory() = default;

    AmiiboHistory& operator=(const AmiiboHistory& other) {
        _0 = other._0;
        _4 = other._4;
        sead::MemUtil::copy(_8, other._8, sizeof(_8));
        mName = other.mName;
        return *this;
    }

    sead::FixedSafeString<48>& getName() { return mName; }
    const sead::FixedSafeString<48>& getName() const { return mName; }

private:
    u32 _0;
    u32 _4;
    u8 _8[0x104];
    sead::FixedSafeString<48> mName;  // 0x110
};
KSYS_CHECK_SIZE_NX150(AmiiboHistory, 0x158);

}  // namespace uking
