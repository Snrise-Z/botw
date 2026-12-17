#include "Game/Actor/AI/aiUnarmedWeaponEquipableEnemyAct.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

UnarmedWeaponEquipableEnemyAct::UnarmedWeaponEquipableEnemyAct(const InitArg& arg)
    : EnemySearch(arg) {
    mIsLookingAround = false;
}

UnarmedWeaponEquipableEnemyAct::~UnarmedWeaponEquipableEnemyAct() = default;

bool UnarmedWeaponEquipableEnemyAct::init_(sead::Heap* heap) {
    return EnemySearch::init_(heap);
}

void UnarmedWeaponEquipableEnemyAct::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemySearch::enter_(params);
    mIsLookingAround = false;
}

void UnarmedWeaponEquipableEnemyAct::leave_() {
    EnemySearch::leave_();
}

void UnarmedWeaponEquipableEnemyAct::calc_() {
    if (!mIsLookingAround)
        EnemySearch::calc_();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("見まわす"))
            setFinished();
    }
}

void UnarmedWeaponEquipableEnemyAct::onNoWeaponFound() {
    if (!isCurrentChild("見まわす"))
        NavMove::changeToLookAround();
}

void UnarmedWeaponEquipableEnemyAct::changeToLookAround() {
    NavMove::changeToLookAround();
    mIsLookingAround = true;
}

bool UnarmedWeaponEquipableEnemyAct::getFoundPathPos(sead::Vector3f* out) {
    if (getPathState() == 1) {
        sead::Vector3f goal_pos;
        sead::Vector3f result_pos;
        if (getFoundPathPosLockedMaybe(&goal_pos) && getSearchResultPosLockedMaybe(&result_pos)) {
            const f32 dx = goal_pos.x - result_pos.x;
            const f32 dz = goal_pos.z - result_pos.z;
            if (sead::Mathf::sqrt(dx * dx + dz * dz) >= getReachDist())
                return false;
        }
    }

    return NavMove::getFoundPathPos(out);
}

void UnarmedWeaponEquipableEnemyAct::loadParams_() {
    EnemySearch::loadParams_();
}

}  // namespace uking::ai
