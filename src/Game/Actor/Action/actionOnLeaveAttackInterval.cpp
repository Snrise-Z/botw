#include "Game/Actor/Action/actionOnLeaveAttackInterval.h"

#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actEnemyAttackInterval.h"

namespace uking::action {

OnLeaveAttackInterval::OnLeaveAttackInterval(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OnLeaveAttackInterval::~OnLeaveAttackInterval() = default;

bool OnLeaveAttackInterval::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OnLeaveAttackInterval::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void OnLeaveAttackInterval::leave_() {
    auto* enemy = static_cast<uking::act::Enemy*>(mActor);
    if (!enemy)
        return;

    enemy->mGlobalNoAtkTimer.reset(
        uking::act::getRandomAttackInterval(1.0f, &enemy->mAttackInterval));
}

void OnLeaveAttackInterval::loadParams_() {}

void OnLeaveAttackInterval::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
