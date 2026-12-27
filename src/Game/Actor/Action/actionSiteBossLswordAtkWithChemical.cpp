#include "Game/Actor/Action/actionSiteBossLswordAtkWithChemical.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

SiteBossLswordAtkWithChemical::SiteBossLswordAtkWithChemical(const InitArg& arg)
    : SiteBossLswordAttack(arg), mAttackSE() {}

SiteBossLswordAtkWithChemical::~SiteBossLswordAtkWithChemical() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (enemy && mEmitNum_s) {
        for (s32 i = 0; i < *mEmitNum_s * 2; ++i) {
            const sead::FormatFixedSafeString<32> name("%s%d", mEmitPartsName_s.cstr(), i);
            auto* parts = enemy->getPartsActorList();
            if (ksys::act::getActorPartsActor(parts, name).hasProc()) {
                ksys::act::ActorLinkConstDataAccess part;
                ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), &part);
                part.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
            }
            ksys::act::removeActorPartsActorRef(parts, name);
        }
    }
    mBgSensor = nullptr;
    mGroundHits.freeBuffer();
    mGroundPositions.freeBuffer();
}

// NON_MATCHING: the base InstParamPack vptr store survives until Buffer::clear returns,
// then Clang installs the ActorInstParams vptr. The call only clears the embedded buffer.
bool SiteBossLswordAtkWithChemical::init_(sead::Heap* heap) {
    if (!SiteBossLswordAttack::init_(heap))
        return false;

    if (!uking::ai::isActorSpawnBlocked()) {
        uking::act::ActorInstParams params;
        s32 num_dead_blights = uking::act::getNumberOfDeadBlights();
        if (auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor)) {
            const u32 scale_type = boss->mStrengthScaleType & ~3u;
            if (scale_type == 4)
                num_dead_blights = 3;
            else if (scale_type == 8)
                num_dead_blights = 4;
        }

        const s32 power_bonus = *mAddAttackPower_s * num_dead_blights;
        const s32 attack_power = *mEmitAttackDamage_s + power_bonus;
        const s32 min_damage = *mEmitActorMinDamage_s + power_bonus;
        params->add(attack_power, "AttackPower");
        params->add(*mScaleTime_s, "ScaleTime");
        params->add(min_damage, "AtMinDamage");

        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
            for (s32 i = 0; i < *mEmitNum_s * 2; ++i) {
                const sead::FormatFixedSafeString<32> name("%s%d", mEmitPartsName_s.cstr(), i);
                auto* proc = ksys::act::ActorCreator::instance()->createActor(
                    mEmitActorName_s.cstr(),
                    ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params, true, false);
                if (auto* actor = sead::DynamicCast<ksys::act::Actor>(proc)) {
                    auto* parts = enemy->getPartsActorList();
                    ksys::act::addActorPartsActorRef(parts, name, heap);
                    ksys::act::setActorPartsActor(parts, name, actor);
                }
            }
        }
    }

    if (!mBgSensor)
        mBgSensor =
            mActor->findPhysicsBodyByName(ksys::act::getStr_EntitySensor().cstr(), "BgSensor");

    // Ground samples are per emission, not per actor in the double-sized pool.
    mGroundHits.tryAllocBuffer(*mEmitNum_s, heap);
    mGroundPositions.tryAllocBuffer(*mEmitNum_s, heap);
    return true;
}

void SiteBossLswordAtkWithChemical::enter_(ksys::act::ai::InlineParamPack* params) {
    SiteBossLswordAttack::enter_(params);
    mAttackStarted = false;
    mEmissionInterrupted = false;
    mAttackSEStarted = false;
    mEmittedCount = 0;
    mEmitTimer.reset(*mEmitStartFrame_s, 0.0f);
    mGroundHits.fill(false);
    mGroundPositions.fill(sead::Vector3f::zero);
}

void SiteBossLswordAtkWithChemical::sleepChemicalPartsAndFadeSLink() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        for (s32 i = 0; i < *mEmitNum_s * 2; ++i) {
            const sead::FormatFixedSafeString<32> name("%s%d", mEmitPartsName_s.cstr(), i);
            auto* parts = enemy->getPartsActorList();
            if (!ksys::act::getActorPartsActor(parts, name).hasProc())
                continue;

            ksys::act::ActorLinkConstDataAccess part;
            ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), &part);
            if (part.isStateCalc())
                part.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }
    if (!mCallSEKeyAtAtOn_s.isEmpty() && mAttackSEStarted && mAttackSE.isValid(1))
        mAttackSE.fadeXLink();
}

void SiteBossLswordAtkWithChemical::leave_() {
    SiteBossLswordAttack::leave_();
}

void SiteBossLswordAtkWithChemical::loadParams_() {
    SiteBossLswordAttack::loadParams_();
    getStaticParam(&mEmitNum_s, "EmitNum");
    getStaticParam(&mEmitInterval_s, "EmitInterval");
    getStaticParam(&mEmitAttackDamage_s, "EmitAttackDamage");
    getStaticParam(&mEmitActorMinDamage_s, "EmitActorMinDamage");
    getStaticParam(&mEmitOffsetFromParent_s, "EmitOffsetFromParent");
    getStaticParam(&mEmitIntervalDist_s, "EmitIntervalDist");
    getStaticParam(&mEmitIntervalRotate_s, "EmitIntervalRotate");
    getStaticParam(&mEmitScale_s, "EmitScale");
    getStaticParam(&mEmitMaxScale_s, "EmitMaxScale");
    getStaticParam(&mScaleTime_s, "ScaleTime");
    getStaticParam(&mEmitStartFrame_s, "EmitStartFrame");
    getStaticParam(&mEmitAngleFromParent_s, "EmitAngleFromParent");
    getStaticParam(&mEmitActorSpeedRotate_s, "EmitActorSpeedRotate");
    getStaticParam(&mEmitActorName_s, "EmitActorName");
    getStaticParam(&mEmitPartsName_s, "EmitPartsName");
    getStaticParam(&mCallSEKeyAtAtOn_s, "CallSEKeyAtAtOn");
    getStaticParam(&mEmitActorSpeed_s, "EmitActorSpeed");
}

void SiteBossLswordAtkWithChemical::calc_() {
    SiteBossLswordAttack::calc_();
}

}  // namespace uking::action
