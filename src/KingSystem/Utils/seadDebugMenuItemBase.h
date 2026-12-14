#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

/// A single entry of a debug menu page.
class DebugMenuItemBase {
public:
    SEAD_RTTI_BASE(DebugMenuItemBase)

    virtual ~DebugMenuItemBase() = default;

    // 0x08: not decompiled yet.
    u8 _8[0x10];

    /// Label displayed for this entry.
    sead::FixedSafeString<100> mName;  // 0x18
};

}  // namespace sead
