#pragma once

#include "Game/Actor/actDynamicActor.h"

namespace uking::act {

/// The Divine Beast boss "Remains".
/// Only the parts that are needed so far are modelled here.
class Remains : public DynamicActor {
    SEAD_RTTI_OVERRIDE(Remains, DynamicActor)
public:
    /* 0xb90 */ u8 _b90[0x29];
    /// Set when the boss has to hard-set (snap) its physics transform on the next calc instead of
    /// moving normally; reset by Remains::snapPhysicsTransformToGrid after it has been consumed.
    /* 0xbb9 */ bool mShouldSnapPhysicsTransform{};
    /* 0xbba */ u8 _bba[0x6];
};
KSYS_CHECK_SIZE_NX150(Remains, 0xbc0);

}  // namespace uking::act
