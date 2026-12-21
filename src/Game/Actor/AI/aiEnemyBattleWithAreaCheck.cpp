#include "Game/Actor/AI/aiEnemyBattleWithAreaCheck.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyBattleWithAreaCheck::EnemyBattleWithAreaCheck(const InitArg& arg) : EnemyBattle(arg) {}

EnemyBattleWithAreaCheck::~EnemyBattleWithAreaCheck() = default;

bool EnemyBattleWithAreaCheck::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void EnemyBattleWithAreaCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
}

void EnemyBattleWithAreaCheck::calc_() {
    EnemyBattle::calc_();
}

void EnemyBattleWithAreaCheck::leave_() {
    EnemyBattle::leave_();
}

void EnemyBattleWithAreaCheck::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackVMin_s, "AttackVMin");
    getStaticParam(&mAttackVMax_s, "AttackVMax");
    getStaticParam(&mAttackFar_s, "AttackFar");
}

bool EnemyBattleWithAreaCheck::isTargetInAttackAngle() {
    if (!EnemyBattle::isTargetInAttackAngle())
        return false;

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const sead::Vector3f* target_pos = getEnemyTargetPos(mActor);
    const f32 dy = target_pos->y - actor_pos.y;
    if (*mAttackVMin_s <= dy && dy <= *mAttackVMax_s) {
        const f32 range = *mAttackFar_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
        const f32 dx = target_pos->x - actor_pos.x;
        const f32 dz = target_pos->z - actor_pos.z;
        return dx * dx + dz * dz <= range * range;
    }

    return false;
}

}  // namespace uking::ai
