#include "Game/Actor/AI/aiEnemyChemTargetAction.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyChemTargetAction::EnemyChemTargetAction(const InitArg& arg) : EnemyTargetAction(arg) {}

EnemyChemTargetAction::~EnemyChemTargetAction() = default;

bool EnemyChemTargetAction::init_(sead::Heap* heap) {
    return EnemyTargetAction::init_(heap);
}

void EnemyChemTargetAction::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyTargetAction::enter_(params);
}

void EnemyChemTargetAction::calc_() {
    EnemyTargetAction::calc_();
}

void EnemyChemTargetAction::leave_() {
    EnemyTargetAction::leave_();
}

void EnemyChemTargetAction::loadParams_() {
    EnemyTargetAction::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool EnemyChemTargetAction::isTargetWithinAttackReach() {
    if (EnemyTargetAction::isTargetWithinAttackReach())
        return true;

    sead::Matrix34f mtx;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    accessor.getRigidBodyMtx(&mtx);
    const sead::Vector3f target_pos = mtx.getTranslation();

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const f32 dx = target_pos.x - actor_pos.x;
    const f32 dz = target_pos.z - actor_pos.z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);

    const f32 reach = accessor.getChemicalReachMaybe() + *mActionDist_s +
                      uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
    return dist < reach;
}

void EnemyChemTargetAction::addChildActionParams(ksys::act::ai::InlineParamPack* params) {
    params->addActor(*mTargetActor_d, "TargetActor", -1);
}

}  // namespace uking::ai
