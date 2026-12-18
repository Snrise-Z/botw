#include "Game/Actor/AI/aiUtil.h"

#include <limits>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiAssassinBossIronBallAttack.h"
#include "Game/Actor/AI/aiBezierRailMove.h"
#include "Game/Actor/AI/aiBokoblinRestraint.h"
#include "Game/Actor/AI/aiBowShoot.h"
#include "Game/Actor/AI/aiBreathAttackEnemyBattle.h"
#include "Game/Actor/AI/aiChemicalWeaponRoot.h"
#include "Game/Actor/AI/aiCliffStopEnemyNormal.h"
#include "Game/Actor/AI/aiDomesticNormal.h"
#include "Game/Actor/AI/aiDragonFireRoot.h"
#include "Game/Actor/AI/aiEnemyHide.h"
#include "Game/Actor/AI/aiEnemyMoveToGround.h"
#include "Game/Actor/AI/aiEnemyNoiseTarget.h"
#include "Game/Actor/AI/aiEnemyRecognizeTarget.h"
#include "Game/Actor/AI/aiEnemyRecognizeTargetBase.h"
#include "Game/Actor/AI/aiIsEnemyPickableWeaponActorFilter.h"
#include "Game/Actor/AI/aiProcHandleLink.h"
#include "Game/Actor/AI/aiTargetInfo.h"
#include "Game/Actor/System/actBodyHit.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actBullet.h"
#include "Game/Actor/actDragonChallengeMgr.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNavSearchControl.h"
#include "Game/Actor/actWeapon.h"
#include "Game/EnemyHideMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Map/mapRailMover.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

/// Used by the "or empty" target-link accessors when the actor has no target.
ksys::act::BaseProcLink sEmptyTargetLink;

namespace {
// XLink property and event used to drive the chemical weapon's power effects.
constexpr u32 cXLinkPropertyChemicalPower = 27;
constexpr s32 cXLinkEventChemicalPower = 28;
}  // namespace

const sead::Vector3f* getEnemyTargetCenterPos(ksys::act::Actor* actor) {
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
        auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);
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
        auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);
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
    ksys::act::addActorPartsActorRef(enemy->getPartsActorList(), name, heap);

    auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);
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

    ksys::act::setActorPartsActor(enemy->getPartsActorList(), name, bullet_actor);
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

// NON_MATCHING: pure codegen difference. The original keeps the two components of the direction
// vector in general-purpose registers across the calculations, while this build keeps them in
// callee-saved floating point registers; all arithmetic and the result are identical.
bool getAngleToChargingPlayerBodyHit(DomesticNormal* ai, f32* out_angle) {
    const s32 num_body_hits = uking::act::getNumBodyHitsForActor(ai->getActor());

    for (s32 i = 0; i < num_body_hits; ++i) {
        auto* hit = uking::act::getBodyHit(ai->getActor(), i);
        if (!hit)
            continue;
        if (!ksys::act::isPlayerProfile(&hit->mLink))
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(&hit->mLink, &accessor))
            continue;

        // The player must be moving towards the actor, fast enough to stagger it.
        const sead::Vector2f vel_delta(
            ksys::act::acc::getVelocity(accessor).x - ai->getActor()->getVelocity().x,
            ksys::act::acc::getVelocity(accessor).z - ai->getActor()->getVelocity().z);
        sead::Vector2f delta(accessor.getActorMtx().getTranslation().x -
                                 ai->getActor()->getMtx().getTranslation().x,
                             accessor.getActorMtx().getTranslation().z -
                                 ai->getActor()->getMtx().getTranslation().z);
        if (vel_delta.dot(delta) * (1.0f / delta.length()) < -*ai->mStaggerVelocityThreshold_s) {
            // Angle between the actor's front direction and the direction towards the player,
            // signed by the side the player is on.
            sead::Vector2f dir;
            if (auto* controller = ai->getActor()->getCharacterController()) {
                dir.set(controller->mVelocity.x, controller->mVelocity.z);
            } else {
                sead::Vector3f front = ai->getActor()->getMtx().getBase(2);
                front.y = 0.0f;
                front.normalize();
                dir.set(front.x, front.z);
            }

            delta.normalize();
            const f32 dot = dir.dot(delta);
            const f32 angle =
                sead::Mathf::rad2deg(sead::Mathf::acos(sead::Mathf::clamp(dot, -1.0f, 1.0f)));
            const f32 cross = dir.cross(delta);
            *out_angle = angle * (cross >= 0.0f ? 1.0f : -1.0f);
            return true;
        }
    }

    return false;
}

void getGroundPosAheadOfActor(CliffStopEnemyNormal* ai, sead::Vector3f* out_pos, f32 dist) {
    namespace phys = ksys::phys;

    auto* actor = ai->getActor();
    const sead::Vector3f pos = actor->getMtx().getTranslation();

    phys::RayCastBodyQuery query(nullptr, phys::GroundHit::HitAll);

    const sead::Vector3f ahead = pos + actor->getMtx().getBase(2) * dist;
    const sead::Vector3f up = actor->getMtx().getBase(1);
    query.setStartAndEnd(ahead + up, ahead - up * 8.0f);
    query.enableLayer(phys::ContactLayer::EntityGround);
    query.enableLayer(phys::ContactLayer::EntityGroundRough);
    query.enableLayer(phys::ContactLayer::EntityGroundObject);

    if (query.worldRayCast(phys::ContactLayerType::Entity))
        query.getHitPosition(out_pos);
}

// NON_MATCHING: pure codegen difference. This build materialises the XLink event value by
// converting the byte flag to a boolean (a comparison followed by a conditional set), whereas the
// original passes the stored byte through unchanged; the value handed to xlinkEventOn is the same.
void updateWeaponChemicalEnergyAS(ChemicalWeaponRoot* ai) {
    auto* weapon = sead::DynamicCast<uking::act::Weapon>(ai->getActor());
    if (!weapon)
        return;

    auto* as_list = weapon->getASList();
    if (!as_list)
        return;

    auto* parent = weapon->getParentActor();
    if (parent) {
        // Hide the charge effect while the parent actor is burning.
        if (auto* chemical = parent->getChemicalStuff()) {
            if (chemical->mElementState == 1) {
                as_list->invokeSequenceFunction(0, 1, &ksys::as::Sequence::setModelEffectAmount,
                                                0.0f);
                return;
            }
        }

        // An enemy that is interested in the weapon (bit 16) resets the charge effect.
        if (ksys::act::isEnemyProfile(parent)) {
            auto* enemy = sead::DynamicCast<uking::act::Enemy>(parent);
            if (enemy && enemy->mInterestTargetFlags.isOnBit(16)) {
                if (ai->mChemicalASState == 2)
                    return;

                as_list->resetSequence(0, 1, true);
                ai->mChemicalASState = 2;
                return;
            }
        }
    }

    as_list->invokeSequenceFunction(0, 1, &ksys::as::Sequence::setModelEffectAmount, 1.0f);

    if (!weapon->mChemicalEnergy)
        return;

    const s32 max_energy =
        static_cast<s32>(uking::act::getChemicalEnergyMax(weapon->mChemicalEnergy));
    if (max_energy < 1)
        return;

    f32 energy = 0.0f;
    if (weapon->mChemicalEnergy)
        energy = weapon->mChemicalEnergy->mEnergy;
    const f32 ratio = energy / static_cast<f32>(max_energy);

    if (ratio >= 1.0f) {
        if (ai->mChemicalASState != 1) {
            if (as_list->hasAS("ChemFull"))
                as_list->startAnimationMaybe(-1.0f, -1.0f, "ChemFull", 0, 1, true);
            ai->mChemicalASState = 1;
        }
    } else {
        if (ai->mChemicalASState != 0) {
            if (as_list->hasAS("ChemCharge"))
                as_list->startAnimationMaybe(-1.0f, -1.0f, "ChemCharge", 0, 1, true);
            ai->mChemicalASState = 0;
        }
        as_list->setSequenceValue(0, 1, ratio);
    }

    bool power_on = weapon->hasChemicalEnergyForUse();
    if (!power_on)
        power_on = ai->mIsChemicalOffensive;
    weapon->setXLinkPropertyValue(cXLinkPropertyChemicalPower, ratio, false);
    weapon->xlinkEventOn(cXLinkEventChemicalPower, power_on, false);
}

void registerDragonToChallengeMgr(DragonFireRoot* ai) {
    if (!act::DragonChallengeMgr::instance())
        return;

    if (act::DragonChallengeMgr::instance()->incrementActiveCount() == 0) {
        ksys::gdt::setFlag_BalladOfHeroRito_Dragon_Passing(false, false);
        if (act::DragonChallengeMgr::instance())
            act::DragonChallengeMgr::instance()->setAllStateFlags(false);
    }

    auto* mgr = act::DragonChallengeMgr::instance();
    const bool effect = ksys::gdt::getFlag_BalladOfHeroRito_DragonEffect(false);
    const bool success = ksys::gdt::getFlag_BalladOfHeroRito_DragonSuccess(false);
    mgr->setStateFlag(0, effect && !success);
    act::DragonChallengeMgr::instance()->clearDropWait();
}

void setTargetFromActorLink(TargetInfo* target, ksys::act::BaseProcLink* link) {
    target->mLink = link;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    accessor.getActorMtx().getTranslation(target->mPosition);
    target->mMtx = accessor.getActorMtx();
}

void initNoticeTargetFromAwarenessInstance(TargetInfo* target, ksys::act::AwarenessSource* source) {
    target->mLink = &source->getTargetLink();
    target->mPosition = source->getLastPos();
    target->mMtx = source->getMtx();
}

/// How close a dragon has to be to the Dragon Challenge dungeon to make the challenge pass.
static constexpr f32 cDragonChallengeDistance = 500.0f;

void updateDragonChallengePassingFlag(DragonFireRoot* ai) {
    if (!act::DragonChallengeMgr::instance())
        return;

    const auto distanceToDungeon = [&]() -> f32 {
        auto* mgr = act::DragonChallengeMgr::instance();
        const sead::Vector3f dragon_pos = ai->getActor()->getMtx().getTranslation();
        const sead::Vector3f& dungeon_pos = mgr->getDungeon129Pos();
        const f32 dx = dragon_pos.x - dungeon_pos.x;
        const f32 dz = dragon_pos.z - dungeon_pos.z;
        return sead::Mathf::sqrt(dx * dx + dz * dz);
    };

    if (distanceToDungeon() <= cDragonChallengeDistance &&
        !act::DragonChallengeMgr::instance()->testStateFlag(3)) {
        ksys::gdt::setFlag_BalladOfHeroRito_Dragon_Passing(true, false);
        act::DragonChallengeMgr::instance()->setStateFlagBit(3);
    }

    if (act::DragonChallengeMgr::instance() && distanceToDungeon() <= cDragonChallengeDistance) {
        act::DragonChallengeMgr::instance()->setStateFlagBit(4);
    } else if (act::DragonChallengeMgr::instance()->testStateFlag(4)) {
        ksys::gdt::setFlag_BalladOfHeroRito_Dragon_Passing(false, false);
        act::DragonChallengeMgr::instance()->clearStateFlag(4);
    }
}

void acquireReadyProcHandlesToLinks(sead::Buffer<ProcHandleLink>* handles) {
    for (ProcHandleLink& entry : *handles) {
        if (!entry.mHandle.isAllocatedOrFailed())
            continue;
        if (!entry.mHandle.isProcReady())
            continue;

        if (auto* proc = sead::DynamicCast<ksys::act::BaseProc>(entry.mHandle.getProc())) {
            entry.mLink.acquire(proc, false);
            entry.mHandle.releaseAndWakeProc();
        }
    }
}

bool updateNavGoalNearEnemyTarget(EnemyMoveToGround* ai) {
    auto* control = getEnemyNavSearchControl(ai->getActor());
    if (!control)
        return false;

    sead::Vector3f pos(std::numeric_limits<f32>::quiet_NaN(), std::numeric_limits<f32>::quiet_NaN(),
                       std::numeric_limits<f32>::quiet_NaN());

    if (ai->mState == 2 && hasEnemyTarget(ai->getActor())) {
        pos = *getEnemyTargetPos(ai->getActor());
        ai->mState = 0;
    } else {
        ai->mState = 2;
    }

    if (!findNavMeshPointNearPos(&ai->mTargetPos, ai->getActor(), pos, *ai->mSearchRadius_s,
                                 *ai->mAreaThreshold_s))
        return false;

    if (uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(ai->getActor(), &ai->mTargetPos,
                                                               nullptr, -1))
        return true;

    ai->mState = ai->mState != 0 ? 3 : 1;
    if (auto* impl = control->getImpl()) {
        impl->setGoalPos(ai->mTargetPos);
        control->setState(0);
    }
    return false;
}

void changeToContactState(EnemyRecognizeTargetBase* ai) {
    ai->mCryTimer = static_cast<f32>(*ai->mCryInterval_s);
    const s32 min = *ai->mRandomCryInterval_s;
    const s32 max = *ai->mRandomCryIntervalMax_s;
    ai->mCryInterval = static_cast<f32>(sead::GlobalRandom::instance()->getS32Range(min, max));

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(ai->getActor()), "TargetPos", -1);
    ai->changeChild("連絡", &pack);

    if (ksys::act::isPlayerProfile(getEnemyTargetLinkOrEmpty(ai->getActor()))) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(ai->getActor()))
            enemy->mInterestTargetFlags.setBit(1);
    }
}

void changeToDiscoverState(EnemyRecognizeTargetBase* ai) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(ai->getActor()), "TargetPos", -1);
    ai->changeChild("発見", &pack);

    if (ksys::act::isPlayerProfile(getEnemyTargetLinkOrEmpty(ai->getActor()))) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(ai->getActor()))
            enemy->mInterestTargetFlags.setBit(1);
    }
}

// NON_MATCHING: instruction scheduling and register allocation differ (the Euler angle extraction
// and the call to makeMtxFromForwardAndUp, whose unused trailing argument is set up by the
// original, are identical), so the function is a few instructions shorter.
void requestCreateEquippedActor(EnemyRecognizeTarget* ai, const sead::Vector3f& pos,
                                const sead::Vector3f& forward) {
    sead::Matrix34f mtx;
    ksys::util::makeMtxFromForwardAndUp(&mtx, forward, sead::Vector3f::ey, pos);

    sead::Vector3f rotation;
    mtx.getRotation(rotation);

    uking::act::ActorInstParams params;
    params->addPosition(pos);
    params->addRotation(rotation);
    params->add(6, "@I");
    params->add(ai->mEquipItem1_m, "EquipItem1");
    params->add(ai->mEquipItem2_m, "EquipItem2");

    auto* actor = ai->getActor();
    ksys::act::ActorCreator::instance()->requestCreateActor(
        actor->getName().cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), nullptr,
        &params, nullptr, 1);
}

// NON_MATCHING: register allocation and basic block ordering differ; the sequence of calls and
// bounds checks is identical.
bool getAvailableEnemyWeaponLink(EnemyNoiseTarget* ai, ksys::act::BaseProcLink* out) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(ai->getActor());
    if (!enemy)
        return false;

    if (enemy->isWeaponSlotTakenByPlayerMaybe(*ai->mShieldIdx_s))
        return false;
    if (enemy->isWeaponSlotLostMaybe(*ai->mShieldIdx_s))
        return false;

    ksys::act::BaseProcLink* slots = enemy->getWeaponSlots();
    ksys::act::BaseProcLink* link;
    if (enemy->getNumWeaponSlots() > static_cast<u32>(*ai->mShieldIdx_s))
        link = &slots[*ai->mShieldIdx_s];
    else
        link = slots;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (!link->hasProcInCalcState())
        return false;
    if (accessor.isChemicalStateTwoMaybe(-1))
        return false;

    if (out) {
        auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(link->getProc(nullptr, nullptr));
        out->acquire(weapon, false);
    }
    return true;
}

// NON_MATCHING: the stack slots of the locals and the register allocation differ; the source
// iteration and the sequence of checks are identical.
bool findNearbyUnheldShield(EnemyNoiseTarget* ai) {
    auto* awareness = ai->getActor()->getAwareness();
    if (!awareness)
        return false;

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(ai->getActor());
    if (!enemy)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    IsEnemyPickableWeaponActorFilter filter;
    auto& pool = awareness->getSourcePool();

    for (auto* source = pool.getNextSource(&filter); source; source = pool.getNextSource(&filter)) {
        auto* link = &source->getTargetLink();
        ksys::act::acquireActor(link, &accessor);

        if (accessor.hasProc() && uking::act::Weapon::getWeaponType(accessor) == 4 &&
            link->hasProcInCalcState() &&
            uking::act::isActorWithinDistOfLink(ai->getActor(), link, *ai->mSearchShieldDist_s) &&
            !accessor.isChemicalStateTwoMaybe(-1) &&
            uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(
                ai->getActor(), &source->getLastPos(), nullptr, -1) &&
            !uking::act::Weapon::hasParentActor(accessor)) {
            ksys::act::acquireActor(link, &accessor);
            const sead::Vector3f weapon_pos = accessor.getActorMtx().getTranslation();
            const sead::Vector3f actor_pos = ai->getActor()->getMtx().getTranslation();
            if (uking::act::isSegmentAwayFromEnemyThreats(ai->getActor(), &weapon_pos, &actor_pos,
                                                          *ai->mNoShieldSearchDist_s)) {
                ai->mShieldLink = source->getTargetLink();
            }
        }
    }

    return ai->mShieldLink.hasProc();
}

// NON_MATCHING: instruction scheduling and register allocation differ (in particular the state
// check is done with a comparison against one instead of a test); the logic is identical.
void changeToHideOrTurnTowardsHidePos(EnemyHide* ai) {
    auto* nav = ai->getActor()->getNavMeshCharacter();
    if (nav) {
        const u8 state = nav->getState() | 1;
        if (state == 5)
            nav->setGoalPosFlag();
    }

    EnemyHideMgr::instance()->releaseHidePosition(ai->getActor());

    ai->mHidePos = sead::Vector3f::zero;
    if (nav)
        ai->mHidePos = nav->getSearchGoalPos();

    if (!EnemyHideMgr::instance()->reserveHidePosition(ai->getActor(), ai->mHidePos))
        return ai->changeToLookAround();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(ai->mHidePos, "TargetPos", -1);

    sead::Vector3f dir;
    dir.set(ai->mHidePos.x - ai->getActor()->getMtx().m[0][3], 0.0f,
            ai->mHidePos.z - ai->getActor()->getMtx().m[2][3]);
    dir.normalize();

    const f32 dot = dir.dot(ai->getActor()->getMtx().getBase(2));
    if (dot <= sead::Mathf::cos(*ai->mTurnToHideAngle_s)) {
        ai->changeChild("回転", &pack);
    } else {
        ai->mHideTimer = static_cast<f32>(*ai->mHideTime_s);
        ai->mHideDuration = ai->mHideTimer;
        ai->mLookAroundTimer = -1.0f;
        ai->changeChild("隠れる", &pack);
    }
}

}  // namespace uking::ai
