#pragma once

#include "Game/Actor/Damage/actDamageMgr.h"

namespace uking::act {

/// The damage manager used by the player actor.
///
/// Only the parts needed by already decompiled code are modelled so far.
class DamageMgrPlayer : public DamageMgr {
    SEAD_RTTI_OVERRIDE(DamageMgrPlayer, DamageMgr)
public:
    /// Timer that runs while the player is outside the world's usable area. PlayerBase's
    /// isOutOfWorldMaybe and the abyss/death check read it.
    /* 0x22c */ f32 mOutOfWorldTimer;
};

}  // namespace uking::act
