#pragma once

#include <prim/seadSafeString.h>
#include <xlink2/xlink2Locator.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// Own the SLink locator by value. Locator is polymorphic, but its destructor is not virtual.
class EquipNoiseAsset {
public:
    EquipNoiseAsset() : mLocator() {}

    bool search(xlink2::UserInstanceSLink* user, const sead::SafeString& key) {
        return user->searchAsset(&mLocator, key.cstr());
    }

    const xlink2::Locator& getLocator() const { return mLocator; }

private:
    xlink2::Locator mLocator;
};
KSYS_CHECK_SIZE_NX150(EquipNoiseAsset, 0x18);
static_assert(alignof(EquipNoiseAsset) == alignof(xlink2::Locator));

}  // namespace ksys::snd
