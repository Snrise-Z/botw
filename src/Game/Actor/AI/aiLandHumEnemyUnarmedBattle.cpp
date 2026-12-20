#include "Game/Actor/AI/aiLandHumEnemyUnarmedBattle.h"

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

LandHumEnemyUnarmedBattle::LandHumEnemyUnarmedBattle(const InitArg& arg) : NavMove(arg) {}

LandHumEnemyUnarmedBattle::~LandHumEnemyUnarmedBattle() = default;

void LandHumEnemyUnarmedBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMove::enter_(params);
}

void LandHumEnemyUnarmedBattle::leave_() {
    NavMove::leave_();
}

void LandHumEnemyUnarmedBattle::loadParams_() {
    NavMove::loadParams_();
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mEquipItemSearchIdx_s, "EquipItemSearchIdx");
    getStaticParam(&mSearchWeaponDist_s, "SearchWeaponDist");
    getStaticParam(&mSearchBaseWeaponDist_s, "SearchBaseWeaponDist");
    getStaticParam(&mSearchWeaponTargetDist_s, "SearchWeaponTargetDist");
    getStaticParam(&mSearchBowTargetDist_s, "SearchBowTargetDist");
    getStaticParam(&mGrabCheckRadius_s, "GrabCheckRadius");
    getStaticParam(&mSearchObjectDist_s, "SearchObjectDist");
    getStaticParam(&mItemChaseableSpd_s, "ItemChaseableSpd");
    getStaticParam(&mAttOffset_s, "AttOffset");
    getStaticParam(&mCanGrabHeavy_s, "CanGrabHeavy");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getStaticParam(&mExplosivesAvoidSpeed_s, "ExplosivesAvoidSpeed");
    getStaticParam(&mExplosivesAvoidAng_s, "ExplosivesAvoidAng");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mOnCoHitAllowGrabAngle_s, "OnCoHitAllowGrabAngle");
}

// NON_MATCHING: codegen only. The compiler places the temporary parameter pack at the bottom of
// the stack frame and reuses its slots for the temporary target position lists and the actor
// accessors (3528 bytes instead of 3684), merges the tail of the nav mesh tolerance checks that
// both candidate loops share, drops one redundant empty-slot check when inserting into a freshly
// built position list, and clears the candidate list with sead::ObjList::clear(), which destroys
// the awareness sources through their vtable instead of calling their destructor directly. Every
// call, condition and stored value matches the original.
bool LandHumEnemyUnarmedBattle::updateWeaponPickupTarget() {
    // Keep going towards the weapon the enemy is going for as long as it is still reachable.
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
    collectPickableWeaponsFromAwareness(this);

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
                changeToMoveToTargetPos(pos);
                return true;
            }

            // Register the weapon so that the other enemies do not go for the same one; if it
            // is already taken, wait until it can be picked up.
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
            if (NavMove::getPathState() != 0) {
                NavMove::TargetPosList path_candidates;
                copyTargetPosList(path_candidates, positions);
                requestPathToCandidates(path_candidates);
                auto* child = getCurrentChild();
                if (child->isFinished() || child->isFailed())
                    changeToLookAround();
            }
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

    // The enemy did not find a weapon on its own; look for one near it.
    mWeaponCandidates.clear();

    NavMove::TargetPosList fallback_positions;
    collectNearbyPickableWeapons(this);

    if (mSearchedWeaponLink.hasProcInCalcState()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mSearchedWeaponLink, &accessor);
        sead::Vector3f pos;
        accessor.getActorMtx().getTranslation(pos);
        fallback_positions.emplaceBack(pos);

        if (uking::act::checkNavMeshLineOfSightFromActorToTargetWithRadius(
                mActor, &pos, nullptr, getSearchTolerance(mActor), cWeaponPickupHeightDiff)) {
            if (!NavMove::isCurrentChildGoStraight())
                changeToMoveToTargetPos(pos);
            return true;
        }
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
