#include "Game/Actor/AI/aiRapidAttackAllowSelect.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

RapidAttackAllowSelect::RapidAttackAllowSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RapidAttackAllowSelect::~RapidAttackAllowSelect() = default;

bool RapidAttackAllowSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RapidAttackAllowSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* link = getEnemyTargetLink(mActor);
    if (!link) {
        changeChild("連打許可", params);
        return;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (!accessor.hasProc()) {
        changeChild("連打許可", params);
        return;
    }

    // The attack power of the actor's weapon, before the target's damage reduction.
    f32 power = static_cast<f32>(sead::Mathi::max(uking::act::getEnemyAtkPower(mActor), 1));
    if (auto* weapon =
            static_cast<uking::act::Weapon*>(getEquippedWeaponByIdx(mActor, *mWeaponIdx_s)))
        power = static_cast<f32>(weapon->getEffectiveAttackPower(mActor));

    // The power a hit actually deals, which is always at least 1.
    power -= static_cast<f32>(uking::act::getActorDamageReduction(accessor));
    const f32 hit_power = static_cast<f32>(sead::Mathi::max(static_cast<s32>(power), 1));

    // The target survives AttackNum hits of this power, so allow a rapid attack.
    if (static_cast<f32>(accessor.actorGetLife()) > *mAttackNum_s * hit_power)
        changeChild("連打許可", params);
    else
        changeChild("連打不許可", params);
}

void RapidAttackAllowSelect::calc_() {
    ksys::act::ai::Ai::calc_();
}

void RapidAttackAllowSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RapidAttackAllowSelect::loadParams_() {
    getStaticParam(&mAttackNum_s, "AttackNum");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

bool RapidAttackAllowSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool RapidAttackAllowSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
