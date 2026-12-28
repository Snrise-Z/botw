#include "Game/Actor/AI/aiForestGiantBattle.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

ForestGiantBattle::ForestGiantBattle(const InitArg& arg) : EnemyBattle(arg) {}

ForestGiantBattle::~ForestGiantBattle() = default;

bool ForestGiantBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void ForestGiantBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
}

void ForestGiantBattle::leave_() {
    EnemyBattle::leave_();
}

void ForestGiantBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mForceAttackArea_s, "ForceAttackArea");
}

bool ForestGiantBattle::canAttack() {
    const auto pos = mActor->getMtx().getTranslation();
    if ((pos - *getEnemyTargetPos(mActor)).length() <= *mForceAttackArea_s)
        return true;
    return EnemyBattle::canAttack();
}

bool ForestGiantBattle::isTargetInAttackAngle() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (enemy && enemy->mGlobalNoAtkTimer.value <= sead::Mathf::epsilon()) {
        const auto* target = getEnemyTargetPos(mActor);
        return act::isPosInMtxFrontConeHorizontal(*target, mActor->getMtx(), *mAttackAngle_s);
    }
    return false;
}

void ForestGiantBattle::setAttackParams(ksys::act::ai::InlineParamPack* params) {
    if (auto* link = getEnemyTargetLink(mActor))
        params->addActor(*link, "ShootItem", -1);
    else
        params->addActor(sEmptyTargetLink, "ShootItem", -1);
}

}  // namespace uking::ai
