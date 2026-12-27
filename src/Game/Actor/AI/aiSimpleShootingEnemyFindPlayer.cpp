#include "Game/Actor/AI/aiSimpleShootingEnemyFindPlayer.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

SimpleShootingEnemyFindPlayer::SimpleShootingEnemyFindPlayer(const InitArg& arg)
    : EnemyBaseFindPlayer(arg) {}

SimpleShootingEnemyFindPlayer::~SimpleShootingEnemyFindPlayer() = default;

bool SimpleShootingEnemyFindPlayer::init_(sead::Heap* heap) {
    return EnemyBaseFindPlayer::init_(heap);
}

void SimpleShootingEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBaseFindPlayer::enter_(params);
}

void SimpleShootingEnemyFindPlayer::leave_() {
    EnemyBaseFindPlayer::leave_();
}

void SimpleShootingEnemyFindPlayer::loadParams_() {
    EnemyBaseFindPlayer::loadParams_();
    getStaticParam(&mShootBaseDist_s, "ShootBaseDist");
    getStaticParam(&mShootDistRatio_s, "ShootDistRatio");
}

bool SimpleShootingEnemyFindPlayer::isTargetStateLost(s32 state) const {
    if (state == 2 || state == 3)
        return false;
    return state != 5;
}

bool SimpleShootingEnemyFindPlayer::shouldEnd() const {
    const auto state = getEnemyTargetStateMaybe(mActor);
    return EnemyBaseFindPlayer::shouldEnd() && isTargetStateLost(state);
}

}  // namespace uking::ai
