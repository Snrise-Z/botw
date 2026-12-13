#pragma once

#include <basis/seadTypes.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// Controls the cascade shadow map (manual near/far planes, split distances, ...).
/// Only the fields used by decompiled code are named so far.
class ShadowCascadeCtrl {
public:
    enum class Flag : u16 {
        /// The near plane should be set manually instead of being computed.
        IsNearSetManual = 0x100,
        /// The far plane should be set manually instead of being computed.
        IsFarSetManual = 0x200,
    };

    u8 _0[0x12];  // 0x00

    sead::TypedBitFlag<Flag, u16> mFlags;  // 0x12

    u8 _14[0x540 - 0x14];  // 0x14

    f32 mManualNear;  // 0x540
    f32 mManualFar;   // 0x544
};
KSYS_CHECK_SIZE_NX150(ShadowCascadeCtrl, 0x548);

}  // namespace ksys::gfx
