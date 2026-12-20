#pragma once

#include <prim/seadSafeString.h>

namespace uking::act {

/// A ragdoll bone and the material of the shape that represents it, as configured by an actor's
/// static parameters.
struct RagdollBody {
    sead::SafeString mBoneName;      // 0x00
    sead::SafeString mMaterialName;  // 0x10
};

}  // namespace uking::act
