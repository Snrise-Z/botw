#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <thread/seadAtomic.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// A weapon actor that is tracked by its link together with the time left before it is dropped.
struct WeaponLinkTimer {
    /* 0x00 */ ksys::act::BaseProcLink mLink;
    /// Time left before the link is dropped; only counted down while the weapon has no parent.
    /* 0x10 */ f32 mTimer;
};
KSYS_CHECK_SIZE_NX150(WeaponLinkTimer, 0x18);

/// Tracks the weapon actors linked by the damage info manager in two groups of 16 entries.
/// Stored in uking::act::DamageInfoMgr.
struct WeaponLinkTimers {
    /* 0x000 */ u8 _0[0x20];
    /* 0x020 */ sead::SafeArray<WeaponLinkTimer, 16> mTimers[2];
    /// Set while the timer lists are being modified.
    /* 0x320 */ sead::Atomic<s32> mLock;
};
KSYS_CHECK_SIZE_NX150(WeaponLinkTimers, 0x328);

/// Counts down the timers of the tracked weapon links, and drops the links of weapons that are
/// gone, have a parent actor, or whose timer has run out.
void updateWeaponLinkTimers(WeaponLinkTimers* timers);

}  // namespace uking
