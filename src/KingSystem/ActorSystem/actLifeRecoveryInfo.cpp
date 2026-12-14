#include "KingSystem/ActorSystem/actLifeRecoveryInfo.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace ksys::act {

// NON_MATCHING: instruction scheduling and string-pointer reuse differ. The compiler writes
// mEnabled earlier, materialises the scale factors differently and re-derives the actor name
// pointer for every string comparison instead of reusing it. The values and control flow are
// identical.
void getLifeRecoverParams(LifeRecoverParams* params, Actor* actor) {
    params->mEnabled = 1;

    const f32 max_life = f32(actor->getMaxLife());
    params->mExtraHpMax = sead::Mathi::ceil(max_life * 0.3f);
    params->mMaxLife = actor->getMaxLife();
    params->mRecoverFactor = 0.1f;
    params->mInitialCounter = 45.0f;
    params->mCounterReset = 90.0f;

    if (isLargeEnemy(actor) || hasTag(actor, tags::TeamLynel) ||
        hasTag(actor, tags::TeamGuardianMini) ||
        hasTag(actor, tags::UseBossExHPParamForMasterMode) ||
        actor->getName() == "Enemy_Assassin_Senior") {
        params->mExtraHpMax = sead::Mathi::ceil(max_life * 0.2f);
        params->mRecoverFactor = 0.05f;
        params->mInitialCounter = 30.0f;

        if (actor->getName() == "Priest_Boss_Normal" ||
            actor->getName() == "Priest_Boss_ShadowClone_Real") {
            params->mExtraHpMax = sead::Mathi::ceil(max_life * 0.8f);
        } else if (actor->getName() == "Priest_Boss_Giant") {
            params->mExtraHpMax = sead::Mathi::ceil(max_life * 0.4f);
        }
    }

    if (hasTag(actor, tags::TeamForestGiant)) {
        if (hasTag(actor, tags::TeamStalfos))
            params->mCounterReset = 210.0f;
        else
            params->mCounterReset = 180.0f;
    } else if (actor->getProfile() == "SiteBoss") {
        params->mCounterReset = 270.0f;
    } else if (actor->getName() == "Enemy_Guardian_Mini_Junior") {
        params->mCounterReset = 240.0f;
    } else if (actor->getName() == "Enemy_Guardian_Mini_Middle") {
        params->mCounterReset = 240.0f;
    } else if (actor->getName() == "Enemy_Guardian_Mini_Senior") {
        params->mCounterReset = 360.0f;
    }
}

LifeRecoverInfo::LifeRecoverInfo()
    : mCounterTimer(0.0f, 0.0f, -1.0f), mRecoverTimer(0.0f, 0.0f, -1.0f), mExtraHp(0),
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

    mCounterTimer.value = mInitialCounter;
    mCounterTimer.previous_value = mInitialCounter;
    const volatile s32 bit_recovering = FlagBit_Recovering;
    mFlags &= ~(1 << bit_recovering);
    return true;
}

void LifeRecoverInfo::onApplyDamage_0() {
    mCounterTimer.value = mCounterReset;
    mCounterTimer.previous_value = mCounterReset;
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
        sead::Mathf::ceil(f32(mExtraHpMax) * mRecoverFactor), s32(mCounterTimer.value),
        (mFlags & (1 << bit_force_show)) != 0);
    *output = str.cstr();
}

}  // namespace ksys::act
