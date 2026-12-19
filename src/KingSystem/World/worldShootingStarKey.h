#pragma once

#include <codec/seadHashCRC32.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::world {

/// Identifies a shooting star entry by its ID string.
class ShootingStarKey {
public:
    /// Sets the ID of the shooting star and caches its hash.
    void setKey(const sead::SafeString& id) {
        mId = id;
        mIdHash = sead::HashCRC32::calcStringHash(id);
    }

    /// Cached hash of @a mId, so that entries can be compared cheaply.
    u32 mIdHash = 0;       // 0x00
    sead::SafeString mId;  // 0x08
};
KSYS_CHECK_SIZE_NX150(ShootingStarKey, 0x18);

}  // namespace ksys::world
