#include "Game/Actor/Action/actionElectricAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorLinkEx.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actBullet.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actVacuumShoot.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace uking::action {

ElectricAttack::ElectricAttack(const InitArg& arg) : TimeredASPlay(arg) {}

ElectricAttack::~ElectricAttack() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    const sead::SafeString key = mElectricActorKey_s.cstr();
    ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), key);
}

bool ElectricAttack::init_(sead::Heap* heap) {
    if (!TimeredASPlay::init_(heap))
        return false;

    return createChemicalBulletPartsActor(heap);
}

void ElectricAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    TimeredASPlay::enter_(params);

    mKeepTimer.reset(static_cast<f32>(sead::Mathi::max(*mMaxKeepTimer_s, 1)));
    mHitAfterTimer.reset(static_cast<f32>(*mHitAfterTime_s));
    mBulletActivated = false;
    setupBulletPartsActor();
}

// NON_MATCHING: pure codegen difference. The compiler treats the two timer comparisons as
// ordered, so a NaN timer value would keep the electric effect running instead of putting the
// parts actor to sleep, and it sinks the load of the activation flag into the inactive branch;
// every call and value is identical.
void ElectricAttack::calc_() {
    TimeredASPlay::calc_();

    if (isPartsActorBulletActive())
        mBulletActivated = true;

    // The hit-after timer only runs once the bullet has become active.
    if (mBulletActivated)
        mHitAfterTimer.update();

    mKeepTimer.update();

    if (mKeepTimer.value > sead::Mathf::epsilon() && mHitAfterTimer.value > sead::Mathf::epsilon())
        return;

    sleepPartsActor();
    setFinished();
}

void ElectricAttack::leave_() {
    sleepPartsActor();
    TimeredASPlay::leave_();
}

void ElectricAttack::loadParams_() {
    TimeredASPlay::loadParams_();
    getStaticParam(&mVoltage_s, "Voltage");
    getStaticParam(&mMaxTimer_s, "MaxTimer");
    getStaticParam(&mMaxKeepTimer_s, "MaxKeepTimer");
    getStaticParam(&mHitAfterTime_s, "HitAfterTime");
    getStaticParam(&mElectricActorName_s, "ElectricActorName");
    getStaticParam(&mElectricActorKey_s, "ElectricActorKey");
}

// NON_MATCHING: pure codegen difference. The compiler lays out the two early-exit blocks (no
// actor, and actor is not an enemy) in the opposite order and merges their identical zero stores;
// every call and value is identical.
bool ElectricAttack::createChemicalBulletPartsActor(sead::Heap* heap) {
    if (ksys::act::ActorCreator::instance() &&
        ksys::act::ActorCreator::instance()->isBlockingSpawns())
        return true;

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    bool registered = false;
    if (enemy) {
        bool has_parts_actor;
        {
            const sead::SafeString key = mElectricActorKey_s.cstr();
            has_parts_actor =
                ksys::act::getActorPartsActor(enemy->getPartsActorList(), key).hasProc();
        }
        // An effect is already running if the parts actor under this key is alive.
        if (has_parts_actor)
            return true;
        registered = true;
    }

    ksys::act::InstParamPack params;
    params->addMatrix(enemy->getMtx());
    params->add(0, "AttackPower");
    params->add(static_cast<f32>(*mMaxTimer_s), "ScaleTime");
    params->add(0.0f, "Range");
    ksys::act::ActorCreator::addScale(params, 1.0f);

    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(ksys::act::ActorCreator::instance()->createActor(
            mElectricActorName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            &params, true, false));
    if (!registered || !actor)
        return false;

    bool added;
    {
        const sead::SafeString key = mElectricActorKey_s.cstr();
        added = ksys::act::addActorPartsActorRef(enemy->getPartsActorList(), key, heap);
    }
    if (!added)
        return false;

    {
        const sead::SafeString key = mElectricActorKey_s.cstr();
        ksys::act::setActorPartsActor(enemy->getPartsActorList(), key, actor);
    }

    // The bullet's "ChemicalBulletBindActor" variable is linked back to this actor.
    if (auto* link = sead::DynamicCast<uking::ActorLinkEx>(static_cast<uking::ActorLinkEx*>(
            uking::act::getRootAiTreeVariable(actor, "ChemicalBulletBindActor"))))
        link->mProcLink.acquire(enemy, false);

    if (sead::IsDerivedFrom<uking::act::Bullet>(actor)) {
        auto* bullet = static_cast<uking::act::Bullet*>(actor);
        bullet->setAttackerMaybe(enemy);
        bullet->setOwner(enemy);
    }

    return true;
}

bool ElectricAttack::isPartsActorBulletActive() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;

    const sead::SafeString key = mElectricActorKey_s.cstr();
    ksys::act::BaseProcLink& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), key);
    auto* actor = sead::DynamicCast<ksys::act::Actor>(link.getProc(nullptr, nullptr));
    if (!sead::IsDerivedFrom<uking::act::Bullet>(actor))
        return false;

    // Bit 0x20 is set while the player hit by the bullet is in a damage or death action.
    return (static_cast<uking::act::Bullet*>(actor)->mFlags & 0x20) != 0;
}

void ElectricAttack::setupBulletPartsActor() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    ksys::act::BaseProcLink* link;
    {
        const sead::SafeString key = mElectricActorKey_s.cstr();
        link = &ksys::act::getActorPartsActor(enemy->getPartsActorList(), key);
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    uking::act::setBulletScaleTime(&accessor, enemy, static_cast<f32>(*mMaxTimer_s));
    accessor.setProperties(enemy->getMtx(), nullptr, nullptr, nullptr, false, 0, -1);
}

void ElectricAttack::sleepPartsActor() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    ksys::act::BaseProcLink* link;
    {
        const sead::SafeString key = mElectricActorKey_s.cstr();
        link = &ksys::act::getActorPartsActor(enemy->getPartsActorList(), key);
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

}  // namespace uking::action
