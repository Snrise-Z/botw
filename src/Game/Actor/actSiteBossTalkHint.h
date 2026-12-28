#pragma once

#include "KingSystem/Utils/Types.h"

namespace uking::act {

class SiteBoss;

/// The "talk hint" message balloon that a site boss displays while the player is near it.
class SiteBossTalkHint {
public:
    SiteBossTalkHint() = default;

    /// Closes the message balloon if it is currently shown.
    /// The body (0x71007224d4) has not been decompiled yet; only its behaviour is known.
    void closeMessage();

    /// Initialises the talk hint. @a type selects the message to show, @a life_threshold is the
    /// player life value the hint compares the player's life against and @a life_drop_threshold
    /// is the amount the player's life has to drop from the value recorded at init time.
    /// The body (0x71007224dc) has not been decompiled yet; only its signature is known.
    void init(s32 type, s32 life_threshold, s32 life_drop_threshold);

    /* 0x000 */ SiteBoss* mOwner{};
    /// Whether the talk hint's message balloon is currently shown.
    /* 0x008 */ bool mIsShowing{};
    /* 0x009 */ u8 _9[0x258 - 0x9];
};
KSYS_CHECK_SIZE_NX150(SiteBossTalkHint, 0x258);

}  // namespace uking::act
