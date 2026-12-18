#include "Game/Actor/Action/actionForkEmitShockWave.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actBullet.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::action {

ForkEmitShockWave::ForkEmitShockWave(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkEmitShockWave::~ForkEmitShockWave() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const sead::SafeString& parts_key = mShockWavePartsKey_s;
        ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), parts_key);
    }

    if (mShockWaveActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mShockWaveActorLink, &accessor);
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

bool ForkEmitShockWave::init_(sead::Heap* heap) {
    if (!ksys::act::ai::Action::init_(heap))
        return false;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const sead::SafeString& parts_key = mShockWavePartsKey_s;
        auto* parts = enemy->getPartsActorList();
        ksys::act::addActorPartsActorRef(parts, parts_key, heap);

        if (ksys::act::getActorPartsActor(parts, parts_key).hasProc()) {
            auto* actor = sead::DynamicCast<ksys::act::Actor>(
                ksys::act::getActorPartsActor(parts, parts_key).getProc(nullptr, mActor));
            if (canReuseShockWaveActor(actor))
                return true;
        } else {
            auto* actor = createShockWaveActor();
            if (actor)
                ksys::act::setActorPartsActor(parts, parts_key, actor);
            return true;
        }
    }

    auto* actor = createShockWaveActor();
    mShockWaveActorLink.acquire(actor, false);
    return true;
}

void ForkEmitShockWave::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
    mFlags.set(Flag::Changeable);
    mIsEmitted = false;
    mTimer.reset(0.0f);
}

void ForkEmitShockWave::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkEmitShockWave::loadParams_() {
    getStaticParam(&mPower_s, "Power");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mEmitIntervalTime_s, "EmitIntervalTime");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mMaxScale_s, "MaxScale");
    getStaticParam(&mScaleTime_s, "ScaleTime");
    getStaticParam(&mIsGuardPierce_s, "IsGuardPierce");
    getStaticParam(&mIsForceGuardBreak_s, "IsForceGuardBreak");
    getStaticParam(&mIsIniviciblePierce_s, "IsIniviciblePierce");
    getStaticParam(&mIsHeavy_s, "IsHeavy");
    getStaticParam(&mShockWaveActorName_s, "ShockWaveActorName");
    getStaticParam(&mShockWavePartsKey_s, "ShockWavePartsKey");
}

void ForkEmitShockWave::calc_() {
    if (*mEmitIntervalTime_s >= 0 && !(mTimer.value <= sead::Mathf::epsilon()))
        mTimer.update();

    sead::Matrix34f mtx;
    if (shouldEmit() && getEmitMtx(&mtx))
        emitShockWaveActor(mtx);
}

// NON_MATCHING: instruction scheduling and register allocation differ (the scale time is loaded
// later, the parameter pack is placed at a different stack offset and the attack attribute is kept
// in a different callee-saved register); the calls and values are identical.
ksys::act::Actor* ForkEmitShockWave::createShockWaveActor() {
    s32 attack_attr = 0;
    switch (*mAttackIntensity_s) {
    case 1:
        attack_attr = 1;
        break;
    case 2:
        attack_attr = 2;
        break;
    case 3:
        attack_attr = 4;
        break;
    default:
        break;
    }

    if (*mIsGuardPierce_s)
        attack_attr |= 8;
    if (*mIsIniviciblePierce_s)
        attack_attr |= 0x40;
    if (*mIsForceGuardBreak_s)
        attack_attr |= 0x100;
    if (*mIsHeavy_s)
        attack_attr |= 0x8000;

    s32 power = *mPower_s;
    if (power < 0)
        power = uking::act::getEnemyAtkPower(mActor);

    const s32 at_min_damage = *mAtMinDamage_s;

    ksys::act::InstParamPack params;
    params->addMatrix(mActor->getMtx());
    params->add(attack_attr, "AttackAttr");
    params->add(*mScaleTime_s, "ScaleTime");
    params->add(true, "IsReuseActor");
    params->add(power, "AttackPower");
    params->add(at_min_damage, "AtMinDamage");

    auto* actor = ksys::act::ActorCreator::instance()->createActor(
        mShockWaveActorName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &params, true, false);

    if (sead::IsDerivedFrom<uking::act::Bullet>(actor)) {
        auto* bullet = static_cast<uking::act::Bullet*>(actor);
        bullet->setOwner(mActor);
        bullet->mLinkedActorLink.acquire(mActor, false);
    }

    return actor;
}

// NON_MATCHING: instruction scheduling and register allocation differ (the attack power and
// attack attribute are loaded in a different order and the reuse flag is compared differently);
// the logic is identical.
bool ForkEmitShockWave::canReuseShockWaveActor(ksys::act::Actor* actor) {
    if (!actor)
        return false;

    auto* root_ai = actor->getRootAi();
    if (!root_ai)
        return false;

    const bool* is_reuse_actor{};
    if (!root_ai->getMapUnitParam(&is_reuse_actor, "IsReuseActor"))
        return false;
    if (!*is_reuse_actor)
        return false;

    const s32* attack_power{};
    if (!root_ai->getMapUnitParam(&attack_power, "AttackPower"))
        return false;

    s32 power = *mPower_s;
    if (power < 0)
        power = uking::act::getEnemyAtkPower(mActor);
    if (*attack_power != power)
        return false;

    const f32* scale_time{};
    if (!root_ai->getMapUnitParam(&scale_time, "ScaleTime") || *scale_time != *mScaleTime_s)
        return false;

    const s32* attack_attr{};
    if (!root_ai->getMapUnitParam(&attack_attr, "AttackAttr"))
        return false;

    s32 expected_attack_attr = 0;
    switch (*mAttackIntensity_s) {
    case 1:
        expected_attack_attr = 1;
        break;
    case 2:
        expected_attack_attr = 2;
        break;
    case 3:
        expected_attack_attr = 4;
        break;
    default:
        break;
    }

    if (*mIsGuardPierce_s)
        expected_attack_attr |= 8;
    if (*mIsIniviciblePierce_s)
        expected_attack_attr |= 0x40;
    if (*mIsForceGuardBreak_s)
        expected_attack_attr |= 0x100;
    if (*mIsHeavy_s)
        expected_attack_attr |= 0x8000;

    if (*attack_attr != expected_attack_attr)
        return false;

    const s32* at_min_damage{};
    if (!root_ai->getMapUnitParam(&at_min_damage, "AtMinDamage"))
        return false;

    return *at_min_damage == *mAtMinDamage_s;
}

// NON_MATCHING: the dummy proc link is fetched by calling getDummyBaseProcLink instead of being
// inlined, and the attack event results and sleep state are kept in different registers; the logic
// is identical.
bool ForkEmitShockWave::shouldEmit() {
    if (*mEmitIntervalTime_s >= 0) {
        if (!(mTimer.value <= sead::Mathf::epsilon()))
            return false;
    } else if (mIsEmitted) {
        return false;
    }

    if (!uking::ai::checkASAttackEventActive(mActor, nullptr, 0, 0)) {
        if (!uking::ai::checkASAttackEventEnd(mActor, nullptr, 0, 0))
            return false;
    }

    ksys::act::BaseProcLink* link = &mShockWaveActorLink;
    if (!link->hasProc()) {
        const sead::SafeString& parts_key = mShockWavePartsKey_s;
        auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
        if (enemy)
            link = &ksys::act::getActorPartsActor(enemy->getPartsActorList(), parts_key);
        else
            link = &ksys::act::getDummyBaseProcLink();
    }

    if (!link->hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (accessor.isStateSleep())
        return true;
    return false;
}

// NON_MATCHING: the dummy proc link is fetched by calling getDummyBaseProcLink instead of being
// inlined into a direct global load; every call and value is identical.
void ForkEmitShockWave::emitShockWaveActor(const sead::Matrix34f& mtx) {
    const sead::Vector3f scale(*mMaxScale_s, *mMaxScale_s, *mMaxScale_s);

    ksys::act::BaseProcLink* link = &mShockWaveActorLink;
    if (!link->hasProc()) {
        const sead::SafeString& parts_key = mShockWavePartsKey_s;
        auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
        if (enemy)
            link = &ksys::act::getActorPartsActor(enemy->getPartsActorList(), parts_key);
        else
            link = &ksys::act::getDummyBaseProcLink();
    }

    if (!link->hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (accessor.isStateSleep()) {
        accessor.setProperties(mtx, nullptr, nullptr, &scale, false, 0, -1);
        mIsEmitted = true;
        mTimer.reset(*mEmitIntervalTime_s);
    }
}

}  // namespace uking::action
