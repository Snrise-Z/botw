#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

/// A single entry of a debug menu page.
class DebugMenuItemBase {
public:
    virtual ~DebugMenuItemBase() = default;

    /// Index of the entry within its page.
    s32 mIndex;  // 0x08

    /// Value associated with the entry.
    s32 mValue;  // 0x0c

    /// Nesting level of the entry; zero for a top-level entry.
    s8 mLevel;  // 0x10

    /// Whether the entry is an expanded folder.
    u8 mIsOpened;  // 0x11

    u16 _12;  // 0x12
    u32 _14;  // 0x14

    /// Label displayed for this entry.
    sead::FixedSafeString<100> mName;  // 0x18
};
KSYS_CHECK_SIZE_NX150(DebugMenuItemBase, 0x90);

}  // namespace sead
