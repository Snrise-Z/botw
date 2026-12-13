#include "KingSystem/ActorSystem/actLifeRecoveryInfo.h"

#include <math/seadMathCalcCommon.h>

namespace ksys::act {

LifeRecoverInfo::LifeRecoverInfo()
    : mCounter(0.0f), mCounter2(0.0f), _8(-1.0f), _c(0.0f), _10(0.0f), _14(-1.0f), mExtraHp(0),
      mExtraHpMax(0), mMaxLife(0), mRecoverFactor(0.0f), mInitialCounter(0.0f), mCounterReset(0.0f),
      mFlags(0) {}

// NON_MATCHING: instruction scheduling differs (the bit index is stored earlier and the
// constant used for the shift is materialised later); the instructions are the same.
bool LifeRecoverInfo::init(const LifeRecoverParams& params) {
    mExtraHp = s32(sead::Mathf::min(f32(mExtraHpMax), 0.0f));
    mExtraHpMax = params.mExtraHpMax;
    mMaxLife = params.mMaxLife;
    mRecoverFactor = params.mRecoverFactor;
    mInitialCounter = params.mInitialCounter;
    mCounterReset = params.mCounterReset;

    // The original keeps the bit indices in memory for the shifts.
    const volatile s32 bit_enabled = FlagBit_Enabled;

    const s32 enabled_mask = 1 << bit_enabled;
    if (params.mEnabled)
        mFlags |= enabled_mask;
    else
        mFlags &= ~enabled_mask;

    mCounter = mInitialCounter;
    mCounter2 = mInitialCounter;
    const volatile s32 bit_recovering = FlagBit_Recovering;
    mFlags &= ~(1 << bit_recovering);
    return true;
}

void LifeRecoverInfo::onApplyDamage_0() {
    mCounter = mCounterReset;
    mCounter2 = mCounterReset;
    const volatile s32 bit = FlagBit_Recovering;
    mFlags &= u8(~(1 << bit));
}

bool LifeRecoverInfo::onApplyDamage(s32& damage) {
    const s32 extra_hp = mExtraHp;
    if (extra_hp != 0) {
        const s32 absorbed = sead::Mathi::max(extra_hp - damage, 0);
        damage = damage - extra_hp + absorbed;

        mExtraHp = s32(sead::Mathf::clampMax(f32(absorbed), f32(mExtraHpMax)));
        return absorbed != extra_hp;
    }

    return damage > 0;
}

// NON_MATCHING: instruction scheduling and the stack slot used for the bit index differ;
// the instructions are the same.
void LifeRecoverInfo::printLifeRecoverInfo(u32 life, const char** output) {
    const volatile s32 bit_force_show = FlagBit_ForceShow;
    sead::FormatFixedSafeString<128> str(
        "ExtraHP: %d/%d\nLife: %d/%d\nRecoverable: %d\nRecover: %d\nCounter: %d\nForceShow: %d",
        mExtraHp, mExtraHpMax, life, mMaxLife, mMaxLife - life,
        sead::Mathf::ceil(f32(mExtraHpMax) * mRecoverFactor), s32(mCounter),
        (mFlags & (1 << bit_force_show)) != 0);
    *output = str.cstr();
}

}  // namespace ksys::act
