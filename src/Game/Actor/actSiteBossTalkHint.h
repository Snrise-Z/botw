#pragma once

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The "talk hint" message balloon that a site boss displays while the player is near it.
class SiteBossTalkHint {
public:
    SiteBossTalkHint() = default;

    /// Closes the message balloon if it is currently shown.
    /// The body (0x71007224d4) has not been decompiled yet; only its behaviour is known.
    void closeMessage();

    /* 0x000 */ u8 _0[0x8];
    /// Whether the talk hint's message balloon is currently shown.
    /* 0x008 */ bool mIsShowing{};
    /* 0x009 */ u8 _9[0x258 - 0x9];
};
KSYS_CHECK_SIZE_NX150(SiteBossTalkHint, 0x258);

}  // namespace uking::act
