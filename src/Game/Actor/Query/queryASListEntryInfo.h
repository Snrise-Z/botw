#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace uking::query {

/// Information about the AS sub-entry that the ASList lookup in IsNeedEquipWeapon finds: the
/// entry's name, followed by two values that this query does not use.
struct ASListEntryInfo {
    sead::SafeString name;  // 0x00
    s32 _10;                // 0x10
    s32 _14;                // 0x14
};

}  // namespace uking::query
