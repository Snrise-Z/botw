#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace uking::query {

/// Per-type names of the sand seals ("sunazarashi") that may be ridden. The table is embedded at a
/// fixed offset in a larger file-local static, hence the leading padding.
struct SunazarashiInfo {
    u8 _0[0x148];
    sead::SafeString names[3];
};

}  // namespace uking::query
