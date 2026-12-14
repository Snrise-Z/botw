#pragma once

#include <basis/seadTypes.h>
#include <prim/seadMemUtil.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking {

/// The amiibo data an actor copies from AmiiboMgr before registering an amiibo use. It describes
/// the scanned amiibo by its enum indices and name; the per-entry history data in between has not
/// been decompiled yet, so it is kept as an opaque blob.
class AmiiboHistory {
public:
    AmiiboHistory() = default;

    AmiiboHistory& operator=(const AmiiboHistory& other) {
        mCharacterIdEnumIndex = other.mCharacterIdEnumIndex;
        mAmiiboIdEnumIndex = other.mAmiiboIdEnumIndex;
        sead::MemUtil::copy(mEntries, other.mEntries, sizeof(mEntries));
        mName = other.mName;
        return *this;
    }

    sead::FixedSafeString<48>& getName() { return mName; }
    const sead::FixedSafeString<48>& getName() const { return mName; }

private:
    /// Index of the amiibo's character id in the amiibo character id enum value table.
    u32 mCharacterIdEnumIndex;  // 0x00
    /// Index of the amiibo's id in the amiibo id enum value table.
    u32 mAmiiboIdEnumIndex;  // 0x04
    /// History entry storage; the entry type has not been decompiled yet.
    u8 mEntries[0x104];               // 0x08
    sead::FixedSafeString<48> mName;  // 0x110
};
KSYS_CHECK_SIZE_NX150(AmiiboHistory, 0x158);

}  // namespace uking
