#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// The rate at which the stasis-flash colour is blended in.
f32 getStasisFlashRate();

/// Manages the objects affected by the stasis rune.
class StasisMgr {
    SEAD_SINGLETON_DISPOSER(StasisMgr)

public:
    /// A single object the stasis rune is tracking.
    struct TargetEntry {
        ksys::act::BaseProcLink mLink;  // 0x00
        // The damage record and the effect link; not decompiled yet.
        u8 _10[0x2c8];              // 0x10
        sead::CriticalSection mCs;  // 0x2d8
    };

    virtual ~StasisMgr();

    /// @return the remaining stasis cooldown as a ratio in [0, 1].
    f32 getCooldownRatio();

    /// Sets the remaining stasis cooldown.
    void setCooldownTimer(f32 timer) { mCooldownTimer = timer; }

    /// Whether stasis is currently freezing a target.
    bool isActive() const { return mIsActive != 0; }
    /// Whether stasis was freezing a target on the previous frame.
    bool wasActive() const { return mWasActive != 0; }
    const ksys::act::BaseProcLink& getStasisTargetLink() const { return mStasisTargetLink; }

private:
    // Additional polymorphic base subobjects that have not been decompiled yet.
    u8 _28[0x18];  // 0x28

    u8 _40;  // 0x40
    u8 _41;  // 0x41
    /// Whether stasis is currently freezing a target.
    u8 mIsActive;  // 0x42
    /// The previous value of mIsActive, used to detect when stasis is first applied.
    u8 mWasActive;  // 0x43

    // The cooldown timer, the target array and the manager's other fields; not decompiled yet.
    /// Remaining stasis cooldown, reset to 0 when the stasis rune is reset.
    f32 mCooldownTimer;     // 0x44
    u8 _48[0x32e0 - 0x48];  // 0x48

    /// Link to the actor stasis is currently affecting.
    ksys::act::BaseProcLink mStasisTargetLink;  // 0x32e0
};

}  // namespace uking
