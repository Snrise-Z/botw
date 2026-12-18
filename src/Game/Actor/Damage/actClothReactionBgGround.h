#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A cloth reaction sub-unit that reacts to contact with the background (bg) ground.
class ClothReactionBgGround {
public:
    virtual void activate();
    virtual void deactivate();
    virtual ~ClothReactionBgGround();

protected:
    /* 0x08 */ u8 _8[0x28];

public:
    /// Set while the reaction is active.
    /* 0x30 */ bool mIsActive = false;

protected:
    /* 0x31 */ u8 _31[0x108 - 0x31];
};
KSYS_CHECK_SIZE_NX150(ClothReactionBgGround, 0x108);

}  // namespace uking::act
