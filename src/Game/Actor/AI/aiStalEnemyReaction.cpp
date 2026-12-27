#include "Game/Actor/AI/aiStalEnemyReaction.h"
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

StalEnemyReaction::StalEnemyReaction(const InitArg& arg) : EnemyDefaultReaction(arg) {}

StalEnemyReaction::~StalEnemyReaction() = default;

bool StalEnemyReaction::init_(sead::Heap* heap) {
    return EnemyDefaultReaction::init_(heap);
}

void StalEnemyReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyDefaultReaction::enter_(params);
}

void StalEnemyReaction::leave_() {
    EnemyDefaultReaction::leave_();
}

void StalEnemyReaction::loadParams_() {
    EnemyDefaultReaction::loadParams_();
}

void StalEnemyReaction::changeToBlownOff(ksys::act::ai::InlineParamPack* params) {
    notifyLinkedPlayerOfEnemyDownMaybe(mActor);
    changeChild("ふっとび", params);
}

void StalEnemyReaction::changeToCollapse(ksys::act::ai::InlineParamPack* params) {
    changeToBlownOff(params);
}

void StalEnemyReaction::changeToBigFall(ksys::act::ai::InlineParamPack* params) {
    changeChild("ふっとび", params);
}

// NON_MATCHING: Clang merges the two successful child-name paths without saving which matched,
// and branches directly on the finished and failed results instead of materializing a boolean.
bool StalEnemyReaction::isDead() {
    if (isCurrentChild("ふっとび") || isCurrentChild("突風")) {
        auto* child = getCurrentChild();
        if (!child->isFinished() && !child->isFailed()) {
            if (const auto* life = mActor->getLife(); life && *life <= 0)
                return true;
        }
    }
    return EnemyDefaultReaction::isDead();
}

}  // namespace uking::ai
