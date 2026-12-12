#pragma once

#include <aal/IAssetInfoReadable.h>
#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace xlink2 {
class UserInstance;
}

namespace ksys::xlink {

/// Manages an actor's ELink and SLink effects.
/// TODO: not fully decompiled yet; only the members used by decompiled code are modeled.
class ActorEffects {
public:
    void setSLinkAssetInfoReader(aal::IAssetInfoReadable* reader);

    u8 _0[0x48];
    /// The user instance used for ELink properties.
    xlink2::UserInstance* mELinkUserInstance;  // 0x48
    /// The user instance used for SLink properties.
    xlink2::UserInstance* mSLinkUserInstance;  // 0x50
    u8 _58[0x74];                              // 0x58
    /// Effect flags. Bit 0x80000 is cleared by SiteBossSwordAfterImageMove.
    u32 mFlags;    // 0xcc
    u8 _d0[0x40];  // 0xd0
};
KSYS_CHECK_SIZE_NX150(ActorEffects, 0x110);

}  // namespace ksys::xlink
