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
    // 0x00..0x0f: not decompiled yet
    u8 _0[0x10];

    /// Name used as the event name when the NPC requests one of its own events. Empty when the
    /// schedule does not provide one; the actor's name is used instead in that case.
    sead::SafeString mSelfEventName;  // 0x10

    u8 _20[0x48];  // 0x20..0x67

    // 0x68
    sead::SafeString mTimelineName;

    u8 _78[0x10];  // 0x78

    /// Name of the timeline node the NPC is currently on. Empty when the schedule is not
    /// currently driving a node.
    sead::SafeString mCurrentNodeName;  // 0x88

    u8 _98[0x20];  // 0x98..0xb7

    /// Name of the timeline node the NPC is currently moving along. The traveler AIs only update
    /// the NPC's route entry point while this is non-empty; bad weather clears it.
    sead::SafeString mMoveNodeName;  // 0xb8

    u8 _c8[0x5c];  // 0xc8..0x123

    /// Set while the NPC's terror AI is running. It is not the byte the actor's Talk/LockOn
    /// attention update gates on; that check reads 0x125.
    bool mIsTerrorActive = false;  // 0x124

    u8 _125[0xf3];  // 0x125..0x217

    /// Timeline names that can be picked for the NPC's schedule; which one is used depends on
    /// whether the action path matched the timeline node and on whether that node is a rain
    /// shelter.
    sead::SafeString mDefaultTimelineName;      // 0x218
    sead::SafeString mNodeTimelineName;         // 0x228
    sead::SafeString mRainShelterTimelineName;  // 0x238

    u8 _248[0xb0];  // 0x248..0x2f7

    /// Schedule state flags; bit 1 is set while an animal timeline AI is driving the actor.
    sead::BitFlag32 mFlags;  // 0x2f8
    u8 _2fc[0x4];            // 0x2fc
};
KSYS_CHECK_SIZE_NX150(Schedule, 0x300);

}  // namespace ksys::act
