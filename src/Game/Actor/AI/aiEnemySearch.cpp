#include "Game/Actor/AI/aiEnemySearch.h"

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Damage/actWeaponLinkTimers.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"

namespace uking::ai {

namespace {

/// The height difference the nav mesh line of sight checks used by the weapon search allow.
constexpr f32 cWeaponPickupHeightDiff = 5.0f;

/// Returns the time during which other enemies may not pick up a weapon after this enemy has
/// picked it as its target.
KSYS_ALWAYS_INLINE f32 getWeaponPickForbidTime() {
    f32 time = 60.0f;
    if (auto* global = ksys::act::GlobalParameter::instance()) {
        if (const auto* param = global->getGlobalParam())
            time = static_cast<f32>(param->mEnemyWeaponPickForbidTime.ref());
    }
    return time;
}

/// Returns how far from a target position the nav mesh search of @a actor may end, which is the
/// radius of the actor's nav mesh character scaled by the factor it is searched with.
KSYS_ALWAYS_INLINE f32 getSearchTolerance(ksys::act::Actor* actor) {
    f32 tolerance = 0.0f;
    if (auto* nav = actor->getNavMeshCharacter())
        tolerance = nav->getSearchRadius() * nav->getSearchRadiusScale();
    return tolerance;
}

}  // namespace

// EnemySearch::EnemySearch is not decompiled yet (it initialises the nav mesh search
// state, which is still unmodelled); the definition is added by a later task.

EnemySearch::~EnemySearch() = default;

void EnemySearch::onNoWeaponFound() {
    setFailed();
}

void EnemySearch::changeToLookAround() {
    setFinished();
}

bool EnemySearch::canEquipWeapon(const ksys::act::BaseProcLink& link) {
    return true;
}

void EnemySearch::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMove::enter_(params);
}

void EnemySearch::leave_() {
    NavMove::leave_();
}

void EnemySearch::loadParams_() {
    NavMove::loadParams_();
    getStaticParam(&mEquipItemSearchIdx_s, "EquipItemSearchIdx");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mSearchDist_s, "SearchDist");
    getStaticParam(&mSearchAng_s, "SearchAng");
    getStaticParam(&mIsUseSight_s, "IsUseSight");
    getStaticParam(&mLineReachableWeaponDist_s, "LineReachableWeaponDist");
}

// NON_MATCHING: codegen only. The compiler reuses the stack slots that hold the temporary target
// position lists and the actor accessors (3436 bytes instead of 3564), merges two identical
// requestPathToCandidates call sites into one, and clears the candidate list with
// sead::ObjList::clear(), which destroys the awareness sources through their vtable instead of
// calling their destructor directly. Every call, condition and stored value matches the original.
bool EnemySearch::updateWeaponPickupTarget() {
    // Keep moving towards the weapon the enemy is going for as long as it is still reachable.
    if (NavMove::isCurrentChildGoStraightOrMove() && mSearchedWeaponLink.hasProcInCalcState()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mSearchedWeaponLink, &accessor);
        sead::Vector3f pos;
        accessor.getActorMtx().getTranslation(pos);

        if (uking::act::checkNavMeshLineOfSightFromActorToTargetWithRadius(
                mActor, &pos, nullptr, getSearchTolerance(mActor), cWeaponPickupHeightDiff)) {
            if (isCurrentChildMove())
                changeToMoveToTargetPos(pos);
            return true;
        }
    }

    mWeaponCandidates.clear();

    NavMove::TargetPosList positions;
    collectWeaponCandidates();

    if (!mWeaponCandidates.isEmpty()) {
        // If the enemy knows about a weapon that is not a bow, it ignores the bows.
        bool has_non_bow = false;
        for (auto it = mWeaponCandidates.begin(); it != mWeaponCandidates.end(); ++it) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&it->getTargetLink(), &accessor);
            has_non_bow |= accessor.getProfile().findIndex("Bow") == -1;
        }

        for (auto it = mWeaponCandidates.begin(); it != mWeaponCandidates.end(); ++it) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&it->getTargetLink(), &accessor);

            if (has_non_bow && accessor.getProfile().findIndex("Bow") != -1)
                continue;

            sead::Vector3f pos;
            accessor.getActorMtx().getTranslation(pos);

            if (!uking::act::checkNavMeshLineOfSightFromActorToTargetWithRadius(
                    mActor, &pos, nullptr, getSearchTolerance(mActor), cWeaponPickupHeightDiff)) {
                // The weapon is out of reach; ask the nav mesh search to find a way to it.
                positions.emplaceBack(pos);
                continue;
            }

            if (NavMove::isCurrentChildGoStraightOrMove() || isCurrentChild("回転")) {
                // The enemy is already on its way to a weapon, so go for this one.
                setSearchedWeapon(it->getTargetLink());
                if (!NavMove::isCurrentChildGoStraight())
                    changeToMoveToTargetPos(pos);
                return true;
            }

            // Register the weapon so that the other enemies do not go for the same one; if it
            // is already taken, or if the enemy is busy, wait until it can be picked up.
            if (uking::addWeaponLinkTimer(
                    &uking::act::DamageInfoMgr::instance()->getWeaponLinkTimers(), 0,
                    it->getTargetLink(), getWeaponPickForbidTime())) {
                if (!NavMove::isCurrentChildGoStraight()) {
                    setSearchedWeapon(it->getTargetLink());
                    changeToMoveToTargetPos(pos);
                }
                return true;
            }

            if (!isCurrentChild("武器拾い待ち")) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(it->getLastPos(), "TargetPos", -1);
                changeChild("武器拾い待ち", &pack);
            }
            return true;
        }

        if (NavMove::isCurrentChildGoStraightOrMove()) {
            NavMove::TargetPosList path_candidates;
            copyTargetPosList(path_candidates, positions);
            requestPathToCandidates(path_candidates);
            return true;
        }

        if (isCurrentChild("回転")) {
            NavMove::TargetPosList path_candidates;
            copyTargetPosList(path_candidates, positions);
            requestPathToCandidates(path_candidates);
            NavMove::changeToLookAround();
            return true;
        }

        // None of the weapons can be reached directly; let the nav mesh search route the enemy
        // to the first weapon that is not already taken.
        sead::Vector3f last_pos;
        for (auto it = mWeaponCandidates.begin(); it != mWeaponCandidates.end(); ++it) {
            if (uking::addWeaponLinkTimer(
                    &uking::act::DamageInfoMgr::instance()->getWeaponLinkTimers(), 0,
                    it->getTargetLink(), getWeaponPickForbidTime())) {
                NavMove::changeToLookAround();

                NavMove::TargetPosList pos_list;
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&it->getTargetLink(), &accessor);
                pos_list.emplaceBack(accessor.getActorMtx().getTranslation());

                NavMove::TargetPosList path_candidates;
                copyTargetPosList(path_candidates, pos_list);
                requestPathToCandidates(path_candidates);
                return true;
            }
            last_pos = it->getLastPos();
        }

        if (!isCurrentChild("武器拾い待ち")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(last_pos, "TargetPos", -1);
            changeChild("武器拾い待ち", &pack);
        }
        return true;
    }

    // The enemy did not find a weapon on its own; look for one among the weapons the awareness
    // filters of the enemy let through.
    mWeaponCandidates.clear();

    NavMove::TargetPosList fallback_positions;
    collectFilteredWeaponCandidates(this);

    if (mSearchedWeaponLink.hasProcInCalcState()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mSearchedWeaponLink, &accessor);
        fallback_positions.emplaceBack(accessor.getActorMtx().getTranslation());
    }

    if (!mWeaponCandidates.isEmpty()) {
        for (auto it = mWeaponCandidates.begin(); it != mWeaponCandidates.end(); ++it) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&it->getTargetLink(), &accessor);
            sead::Vector3f pos;
            accessor.getActorMtx().getTranslation(pos);

            if (uking::act::checkNavMeshLineOfSightFromActorToTargetWithRadius(
                    mActor, &pos, nullptr, getSearchTolerance(mActor), cWeaponPickupHeightDiff)) {
                setSearchedWeapon(it->getTargetLink());
                if (!NavMove::isCurrentChildGoStraight())
                    changeToMoveToTargetPos(pos);
                return true;
            }
            fallback_positions.emplaceBack(pos);
        }
    }

    if (fallback_positions.isEmpty())
        return false;

    if (!NavMove::isCurrentChildGoStraightOrMove())
        NavMove::changeToLookAround();

    NavMove::TargetPosList path_candidates;
    copyTargetPosList(path_candidates, fallback_positions);
    requestPathToCandidates(path_candidates);
    return true;
}

}  // namespace uking::ai
