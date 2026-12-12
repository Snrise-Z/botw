#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// A polymorphic descriptor holding a resource path together with a set of state flags.
class ResourcePath {
    SEAD_RTTI_BASE(ResourcePath)
public:
    ResourcePath();

    bool mFlag1 = true;   // 0x8
    bool mFlag2 = true;   // 0x9
    bool mFlag3 = false;  // 0xa
    bool mFlag4 = true;   // 0xb

    sead::SafeString mPath;  // 0x10
};
KSYS_CHECK_SIZE_NX150(ResourcePath, 0x20);

}  // namespace ksys::res
