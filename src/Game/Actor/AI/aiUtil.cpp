#include "Game/Actor/AI/aiUtil.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiAssassinBossIronBallAttack.h"
#include "Game/Actor/AI/aiBezierRailMove.h"
#include "Game/Actor/AI/aiBokoblinRestraint.h"
#include "Game/Actor/AI/aiBowShoot.h"
#include "Game/Actor/AI/aiBreathAttackEnemyBattle.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actBullet.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Map/mapRailMover.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

/// Used by the "or empty" target-link accessors when the actor has no target.
ksys::act::BaseProcLink sEmptyTargetLink;

const sead::Vector3f* getEnemyTargetField454(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(actor);
    ksys::act::BaseProcLink* link = enemy ? &enemy->getTargetInfo().mTargetLink : &sEmptyTargetLink;

    if (!link->hasProc())
        return &sead::Vector3f::zero;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return &ksys::act::acc::getField44C_Vec3(accessor);
}

// NON_MATCHING: pure codegen difference. The compiler routes the loop's early exit and the normal
// exit through a single accessor destructor using a return-value flag, whereas the original emits
// the destructor separately; the computed values are identical.
bool areAssassinBossPartsActorsReadyMaybe(AssassinBossIronBallAttack* ai) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(ai->getActor());
    if (!enemy)
        return false;

    sead::FixedSafeString<32> name;
    ksys::act::ActorLinkConstDataAccess accessor;

    // The parts actors are "ready" once at least one of them is aware (flag bit 25) and none of
    // them is aware without also being alert (flag bit 24).
    bool not_ready = false;
    bool any_aware = false;
    for (s32 i = 0; i < *ai->mIronBallNum_s; ++i) {
        name.format("%s%d", ai->mIronBallPartsName_s.cstr(), i);
        auto& link = ksys::act::getActorPartsActor(&enemy->getPartsActorList(), name);
        ksys::act::acquireActor(&link, &accessor);

        if (accessor.checkFlag2(25)) {
            if (!accessor.checkFlag2(24)) {
                not_ready = true;
                break;
            }
        }
        any_aware = any_aware || accessor.checkFlag2(25);
    }

    if (not_ready)
        return false;
    return any_aware;
}

// NON_MATCHING: pure codegen difference. The compiler routes the "grabbed" exit and the normal
// exit through a single accessor destructor using a return-value flag, whereas the original emits
// the destructor separately; the computed value is identical.
bool isAnyAssassinBossPartsActorMagneGrabbed(AssassinBossIronBallAttack* ai) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(ai->getActor());
    if (!enemy)
        return false;

    sead::FixedSafeString<32> name;
    ksys::act::ActorLinkConstDataAccess accessor;

    for (s32 i = 0; i < *ai->mIronBallNum_s; ++i) {
        name.format("%s%d", ai->mIronBallPartsName_s.cstr(), i);
        auto& link = ksys::act::getActorPartsActor(&enemy->getPartsActorList(), name);
        ksys::act::acquireActor(&link, &accessor);
        if (accessor.isMagneGrabbed())
            return true;
    }

    return false;
}

// NON_MATCHING: pure codegen difference. The compiler assigns the local SafeString and
// ActorInstParams objects to different stack slots and keeps the actor in a different callee-saved
// register; the constructed parameters and the created actor are identical.
void createActorPartsBulletActor(ksys::act::ai::Ai* ai, const sead::SafeString& parts_name_prefix,
                                 const sead::SafeString& bullet_name, s32 index, sead::Heap* heap) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(ai->getActor());
    if (!enemy)
        return;

    sead::FixedSafeString<32> name;
    name.format("%s%d", parts_name_prefix.cstr(), index);
    ksys::act::addActorPartsActor(&enemy->getPartsActorList(), name, heap);

    auto& link = ksys::act::getActorPartsActor(&enemy->getPartsActorList(), name);
    if (link.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        // The original reads these names through cstr(); the results are unused.
        const sead::SafeString& existing_name = accessor.getName();
        existing_name.cstr();
        existing_name.cstr();
        bullet_name.cstr();
        return;
    }

    auto* actor = ai->getActor();
    uking::act::ActorInstParams params;
    params->addPosition(actor->getMtx().getTranslation());

    sead::Vector3f rotation;
    ai->getActor()->getMtx().getRotation(rotation);
    params->addRotation(rotation);
    params->add(9999, "Count");

    auto* bullet_actor = ksys::act::ActorCreator::instance()->createActor(
        bullet_name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params, true,
        false);
    if (!bullet_actor)
        return;

    if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(bullet_actor))
        bullet->setOwner(enemy);

    ksys::act::setActorPartsActor(&enemy->getPartsActorList(), name, bullet_actor);
}

// NON_MATCHING: pure codegen difference. The compiler negates the gravity vector after computing
// its length and assigns the direction, gravity and front-direction vectors to different stack
// slots; the normalized direction and the comparison are identical.
bool isPosWithinActorFrontAngleOnGravityPlane(f32 angle, const sead::Vector3f* pos,
                                              ksys::act::Actor* actor) {
    sead::Vector3f dir = *pos - actor->getMtx().getTranslation();

    sead::Vector3f up_dir;
    uking::act::getActorGravity(&up_dir, actor);
    up_dir = -up_dir;
    if (up_dir.normalize() < sead::Mathf::epsilon())
        up_dir = sead::Vector3f::ey;

    ksys::util::projectOnPlane(&dir, dir, up_dir);
    dir.normalize();

    sead::Vector3f front_dir;
    uking::action::getActorFrontOnGravityPlane(&front_dir, actor);
    return sead::Mathf::cos(angle) <= front_dir.dot(dir);
}

void startRailAtPosForward(BezierRailMove* ai, f32 progress) {
    ai->mRailMover.setRail(ai->getRail(), progress);
    ai->mRailMover.setIsValid(true);
}

// NON_MATCHING: pure codegen difference. The compiler assigns the actor pointer, the position
// components and the parameter name to different registers and reorders the position stores; the
// created actor and its parameters are identical.
void createRockWeaponAndIntimidate(BokoblinRestraint* ai) {
    if (!ai->getActor()->getConnectedCalcChild() && !ai->mProcHandle.isAllocatedOrFailed()) {
        uking::act::ActorInstParams params;
        params->addPosition(ai->getActor()->getMtx().getTranslation());
        ksys::act::ActorCreator::addScale(params,
                                          sead::GlobalRandom::instance()->getF32() * 0.4f + 0.8f);
        ksys::act::ActorCreator::instance()->requestCreateActor(
            "Rock_Weapon", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            &ai->mProcHandle, &params, nullptr, 1);
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*ai->mTargetPos_d, "TargetPos", -1);
    ai->changeChild("威嚇", &pack);
}

// NON_MATCHING: pure codegen difference. The compiler assigns the actor pointer, the position
// components and the parameter name to different registers and reorders the position stores; the
// created actor and its parameters are identical.
bool updateRockWeaponCreation(BokoblinRestraint* ai) {
    if (!ai->mIsNonStalBokoblinOrPart1Present)
        return false;

    if (ai->mProcHandle.isProcReady()) {
        ai->changeToThrowStone();
        return true;
    }

    if (!ai->getActor()->getConnectedCalcChild() && ai->mProcHandle.hasProcCreationFailed()) {
        ai->mProcHandle.deleteProcIfFailed();

        uking::act::ActorInstParams params;
        params->addPosition(ai->getActor()->getMtx().getTranslation());
        ksys::act::ActorCreator::addScale(params,
                                          sead::GlobalRandom::instance()->getF32() * 0.4f + 0.8f);
        ksys::act::ActorCreator::instance()->requestCreateActor(
            "Rock_Weapon", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            &ai->mProcHandle, &params, nullptr, 1);
    }

    return false;
}

// NON_MATCHING: pure codegen difference. The compiler strength-reduces the arrow-handle loop to a
// pointer induction (loop unrolling for the delete loop has to be disabled to match the original's
// rolled loop) and assigns the parameter-setup temporaries to different registers; the created
// actors and their parameters are identical.
void createBowExtraArrowActors(BowShoot* ai, bool delete_existing) {
    auto* weapon = sead::DynamicCast<uking::act::Weapon>(ai->getActor());
    if (!weapon)
        return;
    if (weapon->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::PlayerControl))
        return;

    if (delete_existing) {
#pragma clang loop unroll(disable)
        for (s32 i = 0; i < 20; ++i)
            ai->mArrowHandles[i].deleteProc();
    }

    auto* weapon_for_num = sead::DynamicCast<uking::act::Weapon>(ai->getActor());
    s32 num;
    if (weapon_for_num && weapon_for_num->isBowMultiShot()) {
        auto* weapon_multi = sead::DynamicCast<uking::act::Weapon>(ai->getActor());
        if (!weapon_multi)
            return;
        num = weapon_multi->getBowLeadShotNum();
    } else {
        auto* weapon_rapid = sead::DynamicCast<uking::act::Weapon>(ai->getActor());
        if (!weapon_rapid)
            return;
        if (!weapon_rapid->isBowRapidFire())
            return;
        auto* weapon_rapid2 = sead::DynamicCast<uking::act::Weapon>(ai->getActor());
        if (!weapon_rapid2)
            return;
        num = weapon_rapid2->getBowRapidFireNum();
    }

    if (num < 2)
        return;

    if (!weapon->bowGetArrowName(&ai->mArrowName))
        return;
    if (ai->mArrowName == "Empty")
        return;

    auto* actor = ai->getActor();
    uking::act::ActorInstParams params;
    params->addPosition(actor->getMtx().getTranslation());
    // The arrow is deleted once it is 999 m away from its spawn point.
    params->addDeleteDistanceSq(998001.0f);
    params->addResourceLane(2);

    for (s32 i = 0; i < 20; ++i) {
        auto& handle = ai->mArrowHandles[i];
        if (!handle.isAllocatedOrFailed() || handle.hasProcCreationFailed()) {
            if (handle.hasProcCreationFailed())
                handle.deleteProcIfFailed();

            ksys::act::ActorCreator::instance()->requestCreateActor(
                ai->mArrowName.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
                &handle, &params, nullptr, 2);
        }
    }
}

void addExplosionInstParams(BreathAttackEnemyBattle* ai, uking::act::ActorInstParams* params) {
    auto* actor = ai->getActor();
    auto& inst = *params;

    const s32 attack_power = static_cast<s32>(
        static_cast<f32>(actor->getParam()->getRes().mGParamList->getAttack()->mPower.ref()) *
        *ai->mAttackRatio_s);
    inst->add(attack_power, "AttackPower");
    inst->add(static_cast<f32>(*ai->mEnlargeTime_s), "ScaleTime");
    inst->add(actor->getParam()->getRes().mGParamList->getAttack()->mRange.ref(), "Range");
    ksys::act::ActorCreator::addScale(inst, *ai->mBreathSize_s);
}

}  // namespace uking::ai
