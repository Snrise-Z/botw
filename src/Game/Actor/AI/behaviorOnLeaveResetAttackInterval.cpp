#include "Game/Actor/AI/behaviorOnLeaveResetAttackInterval.h"

#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actEnemyAttackInterval.h"

namespace uking::behavior {

OnLeaveResetAttackInterval::OnLeaveResetAttackInterval(const InitArg& arg) : Behavior(arg) {}

bool OnLeaveResetAttackInterval::init_(sead::Heap* heap) {
    return true;
}

void OnLeaveResetAttackInterval::enter() {}

void OnLeaveResetAttackInterval::calc() {}

void OnLeaveResetAttackInterval::leave() {
    auto* enemy = static_cast<act::Enemy*>(mActor);
    if (!enemy)
        return;

    enemy->mGlobalNoAtkTimer.reset(act::getRandomAttackInterval(1.0f, &enemy->mAttackInterval));
}

void OnLeaveResetAttackInterval::loadParams() {}

}  // namespace uking::behavior
