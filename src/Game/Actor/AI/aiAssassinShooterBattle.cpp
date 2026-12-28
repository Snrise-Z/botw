#include "Game/Actor/AI/aiAssassinShooterBattle.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

AssassinShooterBattle::AssassinShooterBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AssassinShooterBattle::~AssassinShooterBattle() = default;

bool AssassinShooterBattle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AssassinShooterBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void AssassinShooterBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AssassinShooterBattle::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mTiredTime_s, "TiredTime");
    getStaticParam(&mWarpDistNear_s, "WarpDistNear");
    getStaticParam(&mWarpDistFar_s, "WarpDistFar");
    getStaticParam(&mTerritoryDist_s, "TerritoryDist");
    getStaticParam(&mTiredGrHeight_s, "TiredGrHeight");
    getStaticParam(&mIntervalIntensity_s, "IntervalIntensity");
}

bool AssassinShooterBattle::isTargetGroundedOutsideDistRange() {
    auto* actor = mActor;
    const auto target = *getEnemyTargetPos(actor);
    const auto pos = actor->getMtx().getTranslation();
    const sead::Vector2f delta{target.x - pos.x, target.z - pos.z};

    auto ground = *getEnemyTargetPos(mActor);
    ground.y += 0.1f;
    const auto down = -sead::Vector3f::ey;
    if (!act::raycastBgAlongDirMaybe(*mTiredGrHeight_s + 0.1f, &ground, ground, down))
        return false;

    const f32 dist_sq = delta.squaredLength();
    return dist_sq > sead::Mathf::square(*mWarpDistFar_s) ||
           dist_sq < sead::Mathf::square(*mWarpDistNear_s);
}

}  // namespace uking::ai
