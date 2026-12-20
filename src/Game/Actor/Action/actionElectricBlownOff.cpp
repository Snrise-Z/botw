#include "Game/Actor/Action/actionElectricBlownOff.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorLinkEx.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actBullet.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace uking::action {

ElectricBlownOff::ElectricBlownOff(const InitArg& arg) : BlownOff(arg) {}

ElectricBlownOff::~ElectricBlownOff() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    const sead::SafeString key = mElectricActorKey_s.cstr();
    ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), key);
}

bool ElectricBlownOff::init_(sead::Heap* heap) {
    if (!BlownOff::init_(heap))
        return false;

    return createChemicalBulletPartsActor(heap);
}

void ElectricBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    BlownOff::enter_(params);

    if (auto* damage_mgr = uking::act::getDamageMgrDerived(mActor)) {
        // The effect only runs for actors whose damage manager is flagged accordingly; every
        // other actor is treated as inactive.
        if (damage_mgr->checkDamageFlags(0)) {
            const s32 keep_timer = sead::Mathi::max(*mMaxKeepTimer_s, 1);
            mState = 0;
            mTimer.reset(static_cast<f32>(keep_timer));
            syncPartsActorToActorMtx();
            return;
        }
    }

    mState = -1;
}

// NON_MATCHING: pure codegen difference. The compiler treats the timer comparison as ordered, so
// a NaN timer value would take the update path instead of the sleep path; every call and value is
// identical.
void ElectricBlownOff::calc_() {
    BlownOff::calc_();
    if (mState)
        return;

    if (mTimer.value > sead::Mathf::epsilon()) {
        mTimer.update();
    } else {
        mState = 1;
        sleepPartsActor();
    }
}

void ElectricBlownOff::leave_() {
    BlownOff::leave_();
    if (mState)
        return;

    mState = 1;
    sleepPartsActor();
}

// NON_MATCHING: pure codegen difference. The compiler lays out the two early-exit blocks (no
// actor, and actor is not an enemy) in the opposite order and therefore branches into them
// differently; every call and value is identical.
bool ElectricBlownOff::createChemicalBulletPartsActor(sead::Heap* heap) {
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

void ElectricBlownOff::syncPartsActorToActorMtx() {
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
    accessor.setProperties(enemy->getMtx(), nullptr, nullptr, nullptr, false, 0, -1);
}

void ElectricBlownOff::sleepPartsActor() {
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

void ElectricBlownOff::loadParams_() {
    BlownOff::loadParams_();
    getStaticParam(&mVoltage_s, "Voltage");
    getStaticParam(&mMaxTimer_s, "MaxTimer");
    getStaticParam(&mMaxKeepTimer_s, "MaxKeepTimer");
    getStaticParam(&mElectricActorName_s, "ElectricActorName");
    getStaticParam(&mElectricActorKey_s, "ElectricActorKey");
}

}  // namespace uking::action
