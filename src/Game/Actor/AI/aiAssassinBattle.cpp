#include "Game/Actor/AI/aiAssassinBattle.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

AssassinBattle::AssassinBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AssassinBattle::~AssassinBattle() = default;

bool AssassinBattle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AssassinBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void AssassinBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AssassinBattle::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mTiredTime_s, "TiredTime");
    getStaticParam(&mWarpDist_s, "WarpDist");
    getStaticParam(&mBattleBaseDist_s, "BattleBaseDist");
    getStaticParam(&mFirstAttackResetDist_s, "FirstAttackResetDist");
    getStaticParam(&mBattleDistOutDist_s, "BattleDistOutDist");
    getStaticParam(&mFirstAttackAngle_s, "FirstAttackAngle");
    getStaticParam(&mTiredDist_s, "TiredDist");
    getStaticParam(&mFirstAttackDist_s, "FirstAttackDist");
    getStaticParam(&mNearTiredOffset_s, "NearTiredOffset");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

// NON_MATCHING: pure codegen difference. The generated code differs in register allocation and
// instruction scheduling: the actor pointer is reloaded from the AI object instead of being kept
// in a register, and the address of the tired timer is recomputed instead of being kept in a
// register, which makes the function slightly shorter. The BattleBaseDist test in the finished
// 速攻 branch also uses the opposite floating-point condition code: it branches on the ordered
// "less than" result, while the original branches on "not less than" with the two blocks swapped,
// so the same block is reached for every value, NaN included.
void AssassinBattle::calc_() {
    // Whether the actor or its target is in an area that auto placement must avoid; if it is,
    // the battle is given up on.
    mIsNonAutoPlacementArea = false;
    if (auto* mgr = AutoPlacementMgr::instance()) {
        if (mgr->isNonAutoPlacement(mActor->getMtx().getTranslation(), true) ||
            mgr->isNonAutoPlacement(*getEnemyTargetPos(mActor), true))
            mIsNonAutoPlacementArea = true;
    }

    // Whether the target cannot be reached because it is too far away from the nav mesh.
    mIsTargetOffNavMesh = false;
    ksys::act::ActorLinkConstDataAccess target_accessor;
    if (auto* target_link = getEnemyTargetLink(mActor)) {
        ksys::act::acquireActor(target_link, &target_accessor);
        if (!ksys::act::acc::canReachTargetOnNavMesh(target_accessor, 1.5f, 0.5f, mActor))
            mIsTargetOffNavMesh = true;
    }

    // The tired timer runs down outside of the territory, or when the target is not reachable;
    // otherwise it is re-armed with a new random duration. A negative TiredDist disables the
    // territory check, so the timer then only runs down while the target is off the nav mesh.
    bool is_outside_territory;
    if (*mTiredDist_s < 0.0f) {
        // The territory check is disabled.
        is_outside_territory = false;
    } else {
        const sead::Vector3f target_pos = *getEnemyTargetPos(mActor);
        sead::Vector3f home_pos;
        mActor->getHomePos(&home_pos);
        const f32 dx = target_pos.x - home_pos.x;
        const f32 dz = target_pos.z - home_pos.z;
        const f32 dist_sq = dx * dx + dz * dz;
        const f32 tired_dist = *mTiredDist_s;
        const f32 territory_area = *mTerritoryArea_m;
        const f32 range_sq =
            territory_area > 0.0f ? territory_area * territory_area : tired_dist * tired_dist;
        is_outside_territory = dist_sq > range_sq;
    }

    if (is_outside_territory || mIsTargetOffNavMesh) {
        ksys::Timer::update(&mTiredTimer, -1.0f);
    } else if (mTiredTimerMin != mTiredTimerMax) {
        mTiredTimer = static_cast<f32>(
            sead::GlobalRandom::instance()->getS32Range(mTiredTimerMin, mTiredTimerMax));
    } else {
        mTiredTimer = static_cast<f32>(mTiredTimerMin);
    }

    // Horizontal distance between the actor and its target, squared.
    auto target_dist_sq = [this] {
        auto* actor = mActor;
        const sead::Vector3f target_pos = *getEnemyTargetPos(actor);
        const f32 dx = target_pos.x - actor->getMtx().m[0][3];
        const f32 dz = target_pos.z - actor->getMtx().m[2][3];
        return dx * dx + dz * dz;
    };

    // Changes to @a name, passing the target position to the new child.
    auto changeChildWithTargetPos = [this](const char* name) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild(name, &pack);
    };

    if (!isCurrentChild("速攻") && mFirstAttackUsed &&
        target_dist_sq() > *mFirstAttackResetDist_s * *mFirstAttackResetDist_s)
        mFirstAttackUsed = false;

    auto* child = getCurrentChild();
    child->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");

    if (child->isFinished() || child->isFailed()) {
        if (mTiredTimer <= 0.0f || mIsNonAutoPlacementArea) {
            changeChildWithTargetPos("諦め");
            return;
        }

        if (isCurrentChild("通常戦闘")) {
            if (isOutsideLeashAndTargetTowardHome()) {
                changeChildWithTargetPos("内側転移");
                return;
            }
            if (*mWarpDist_s <= 0.0f) {
                changeToStraightApproach();
                return;
            }
            if (target_dist_sq() > *mWarpDist_s * *mWarpDist_s) {
                changeChildWithTargetPos("転移");
                return;
            }
            changeToStraightApproach();
            return;
        }

        if (isCurrentChild("速攻")) {
            if (isOutsideLeashAndTargetTowardHome()) {
                changeChildWithTargetPos("内側転移");
                return;
            }
            if (*mWarpDist_s <= 0.0f) {
                changeToStraightApproach();
                return;
            }
            if (target_dist_sq() > *mWarpDist_s * *mWarpDist_s) {
                changeChildWithTargetPos("転移");
                return;
            }
            if (target_dist_sq() < *mBattleBaseDist_s * *mBattleBaseDist_s)
                changeChild("通常戦闘");
            else
                changeToStraightApproach();
            return;
        }

        if (target_dist_sq() < *mBattleBaseDist_s * *mBattleBaseDist_s) {
            mFirstAttackUsed = true;
            changeChild("通常戦闘");
        } else {
            changeToStraightApproach();
        }
        return;
    }

    if (!child->isChangeable())
        return;

    if (isCurrentChild("通常戦闘")) {
        if (mIsNonAutoPlacementArea || (mTiredTimer <= 0.0f && mIsTargetOffNavMesh)) {
            changeChildWithTargetPos("諦め");
            return;
        }
        if (isOutsideLeashAndTargetTowardHome()) {
            changeChildWithTargetPos("内側転移");
            return;
        }
        bool can_warp;
        if (*mWarpDist_s <= 0.0f)
            can_warp = false;
        else
            can_warp = target_dist_sq() > *mWarpDist_s * *mWarpDist_s;
        if (can_warp) {
            changeChildWithTargetPos("転移");
            return;
        }
        if (mFirstAttackUsed)
            return;
        if (*mFirstAttackDist_s < 0.0f)
            return;
        if (target_dist_sq() <= *mFirstAttackDist_s * *mFirstAttackDist_s) {
            mFirstAttackUsed = true;
            changeChildWithTargetPos("速攻");
        }
        return;
    }

    if (isCurrentChild("直進接近")) {
        if (mTiredTimer <= 0.0f || mIsNonAutoPlacementArea) {
            changeChildWithTargetPos("諦め");
            return;
        }
        if (isOutsideLeashAndTargetTowardHome()) {
            changeChildWithTargetPos("内側転移");
            return;
        }
        if (!uking::act::checkNavMeshLineOfSightFromActorToTarget(mActor, getEnemyTargetPos(mActor),
                                                                  nullptr, 3.0f)) {
            changeChildWithTargetPos("直進不能接近");
            return;
        }
        if (mFirstAttackUsed)
            return;
        if (*mFirstAttackDist_s < 0.0f)
            return;
        if (target_dist_sq() <= *mFirstAttackDist_s * *mFirstAttackDist_s) {
            mFirstAttackUsed = true;
            changeChildWithTargetPos("速攻");
        }
        return;
    }

    if (isCurrentChild("直進不能接近")) {
        if (mTiredTimer <= 0.0f || mIsNonAutoPlacementArea) {
            changeChildWithTargetPos("諦め");
            return;
        }
        if (uking::act::checkNavMeshLineOfSightFromActorToTarget(mActor, getEnemyTargetPos(mActor),
                                                                 nullptr, 3.0f)) {
            changeChildWithTargetPos("直進接近");
            return;
        }
        return;
    }
}

}  // namespace uking::ai
