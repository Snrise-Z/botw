#include "Game/Actor/AI/aiBeeSwarmFindPlayer.h"

namespace uking::ai {

BeeSwarmFindPlayer::BeeSwarmFindPlayer(const InitArg& arg) : FlyingEnemyFindPlayer(arg) {}

BeeSwarmFindPlayer::~BeeSwarmFindPlayer() = default;

bool BeeSwarmFindPlayer::init_(sead::Heap* heap) {
    return FlyingEnemyFindPlayer::init_(heap);
}

void BeeSwarmFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    FlyingEnemyFindPlayer::enter_(params);
}

void BeeSwarmFindPlayer::calc_() {
    FlyingEnemyFindPlayer::calc_();
}

void BeeSwarmFindPlayer::leave_() {
    FlyingEnemyFindPlayer::leave_();
}

void BeeSwarmFindPlayer::loadParams_() {
    FlyingEnemyFindPlayer::loadParams_();
}

bool BeeSwarmFindPlayer::isFinished() const {
    if (ActionBase::isFinished())
        return true;

    if (!isCurrentChild("戦闘"))
        return false;

    const auto* child = getCurrentChild();
    if (child->isFinished())
        return true;

    return child->isFailed();
}

bool BeeSwarmFindPlayer::tryChangeChildInBattle() {
    setFinished();
    return true;
}

}  // namespace uking::ai
