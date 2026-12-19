#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::as {

/// The header of the animation asset a sequence plays. The asset itself is not decompiled yet, so
/// only the two AS names that the AS system reads are modelled.
struct AnimationAssetHeader {
    u8 _00[8];                      // 0x00
    sead::SafeString mName;         // 0x08
    sead::SafeString mPlayingName;  // 0x18
};
KSYS_CHECK_SIZE_NX150(AnimationAssetHeader, 0x28);

}  // namespace ksys::as
