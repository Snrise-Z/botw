#include "Game/Actor/actLastBoss.h"

#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

void LastBoss::preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) {
    setter->set(0x20, 0x10);
    mStateFlags.resetBit(7);
    Enemy::preCalcBegin(setter);
}

void LastBoss::postCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) {
    setter->set(0x20, 0x10);
}

bool LastBoss::isGuard() {
    return false;
}

bool LastBoss::isGuardJust() {
    return (mDamageCallback.mFlags & 1) != 0;
}

// NON_MATCHING: the two comparison operands are materialised in the opposite order, so the
// floating-point compare and the condition flags are swapped; the result is identical.
bool LastBoss::isLifeAtOrBelowMaxRatio(f32 ratio) {
    s32* life = getLife();
    const f32 current = life ? static_cast<f32>(*life) : 1.0f;
    const s32 max_life = getMaxLife();
    const s32 remains = getNumberOfClearedRemains();
    return current <= static_cast<f32>(max_life + remains * -1000) * ratio;
}

// NON_MATCHING: the integer-to-float conversions and the compare have their operands and
// destination registers allocated in the opposite order; the result is identical.
bool LastBoss::isGivenLifeAtOrBelowMaxRatio(f32 ratio, s32 life) {
    const s32 max_life = getMaxLife();
    const s32 remains = getNumberOfClearedRemains();
    return static_cast<f32>(life) <= static_cast<f32>(max_life + remains * -1000) * ratio;
}

bool LastBoss::transitionToSecondHalf(f32 ratio, const sead::SafeString& event_a,
                                      const sead::SafeString& event_b,
                                      const sead::SafeString& event_c,
                                      const sead::SafeString& event_d) {
    loadAuraResidentEventsIfNeeded(event_a, event_b, event_c, event_d);

    if (mStateFlags.isOnBit(0))
        return false;

    if (!transitionToSecondHalf_(ratio))
        return false;

    mStateFlags.setBit(0);
    return true;
}

void LastBoss::unloadResidentEventsA() {
    if (mAuraEventB.isLoaded())
        mAuraEventB.unloadEvent();
    if (mAuraEventC.isLoaded())
        mAuraEventC.unloadEvent();
    if (mAuraEventD.isLoaded())
        mAuraEventD.unloadEvent();
}

void LastBoss::unloadResidentEventsB() {
    if (mGanonDeadEvent.isLoaded())
        mGanonDeadEvent.unloadEvent();
    if (mDemo145Event.isLoaded())
        mDemo145Event.unloadEvent();
}

}  // namespace uking::act
