#pragma once

#include "Game/Actor/Damage/actDamageMgr.h"

namespace uking::act {

/// The damage manager used by the player actor.
class DamageMgrPlayer : public DamageMgr {
    SEAD_RTTI_OVERRIDE(DamageMgrPlayer, DamageMgr)
public:
    ~DamageMgrPlayer() override;

    void resetDamage() override;
    void calcDamage() override;
    s32 getMaxImpulseDamage() override;
    bool shouldIgnoreImpulseDamage(ksys::act::BaseProcLink* link) override;
    bool isIceBreakableByAtk() override;

    void markHitByBeamosBeam() { mHitByBeamosBeam = true; }

    /// Timer that runs while the player is outside the world's usable area. PlayerBase's
    /// isOutOfWorldMaybe and the abyss/death check read it.
    /* 0x22c */ f32 mOutOfWorldTimer;

private:
    /// Whether the timer was active before this frame's update.
    /* 0x230 */ bool mWasOutOfWorldTimerActive;
    /* 0x231 */ bool mIgnoreRequestedImpulseDamage = false;
    /* 0x232 */ bool mHitByBeamosBeam = false;
};
KSYS_CHECK_SIZE_NX150(DamageMgrPlayer, 0x238);

}  // namespace uking::act
