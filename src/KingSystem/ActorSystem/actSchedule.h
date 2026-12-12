#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace ksys::act {

/// An actor's AI schedule. The actor allocates 0x300 bytes for this object and constructs it
/// when an AI schedule resource is present.
///
/// Only the fields that are currently needed are modelled; everything before the timeline
/// name is still unknown.
class Schedule {
public:
    // 0x00..0x67: not decompiled yet
    u8 _0[0x68];

    // 0x68
    sead::SafeString mTimelineName;
};

}  // namespace ksys::act
