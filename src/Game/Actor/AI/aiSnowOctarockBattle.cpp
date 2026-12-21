#include "Game/Actor/AI/aiSnowOctarockBattle.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actLodState.h"

namespace uking::ai {

SnowOctarockBattle::SnowOctarockBattle(const InitArg& arg) : EnemyBattle(arg) {}

SnowOctarockBattle::~SnowOctarockBattle() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the complete object destructor from being folded into the base destructor, which
    // would drop the store of this class's vtable pointer.
    asm("");
#endif
}

bool SnowOctarockBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void SnowOctarockBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    mNonCombatAttackCount = 0;
    EnemyBattle::enter_(params);
}

void SnowOctarockBattle::leave_() {
    EnemyBattle::leave_();
}

void SnowOctarockBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mVacuumPartsKey_s, "VacuumPartsKey");
    getStaticParam(&mShootActorKey_s, "ShootActorKey");
}

// NON_MATCHING: pure codegen difference. The branch that calls setFailed is placed before the
// rest of the function instead of after the epilogue, and the attack-count comparison branches
// in the opposite direction accordingly. The calls, conditions and values are identical.
void SnowOctarockBattle::calc_() {
    if (isFinished() || isFailed())
        return;

    if (isCurrentChild("戦闘攻撃")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            // The enemy kept attacking without ever entering the combat state.
            if (mNonCombatAttackCount >= 5) {
                setFailed();
                return;
            }
        }
    }

    EnemyBattle::calc_();

    if (mNonCombatAttackCount >= 1 && uking::act::isEnemyInCombatStateMaybe(getActor(), true))
        mNonCombatAttackCount = 0;

    auto* child = getCurrentChild();
    child->setDynamicParam(*getEnemyTargetVelocity(getActor()), "TargetVel");
}

bool SnowOctarockBattle::isReadyToAttack() {
    auto* parts = getActor()->getPartsActorList();
    if (!parts)
        return false;

    // At least one of the parts actors the attack relies on has to exist.
    if (!ksys::act::getActorPartsActor(parts, mShootActorKey_s).hasProc() &&
        !ksys::act::getActorPartsActor(parts, mVacuumPartsKey_s).hasProc())
        return false;

    // Close to the camera, the enemy only has to face its target.
    if (auto* lod_state = getActor()->getLodState()) {
        const auto lod_level = lod_state->getLodLevel();
        if (lod_level == ksys::act::LodState::LodLevel::Near ||
            lod_level == ksys::act::LodState::LodLevel::Front)
            return true;
    }

    sead::Vector3f facing_dir;
    calcEnemyTargetFacingDirXZMaybe(&facing_dir, getActor());

    const sead::Vector3f pos = getActor()->getMtx().getTranslation();
    const sead::Vector3f* target_pos = getEnemyTargetPos(getActor());
    sead::Vector3f to_target(pos.x - target_pos->x, 0.0f, pos.z - target_pos->z);
    to_target.normalize();

    return to_target.dot(facing_dir) >= 0.70710677f;
}

void SnowOctarockBattle::setAttackParams(ksys::act::ai::InlineParamPack* params) {
    params->addVec3(*getEnemyTargetVelocity(getActor()), "TargetVel", -1);
}

void SnowOctarockBattle::changeToBattleAttack() {
    if (!uking::act::isEnemyInCombatStateMaybe(getActor(), true))
        mNonCombatAttackCount++;

    EnemyBattle::changeToBattleAttack();
}

}  // namespace uking::ai
