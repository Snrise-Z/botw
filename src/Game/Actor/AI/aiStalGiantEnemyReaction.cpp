#include "Game/Actor/AI/aiStalGiantEnemyReaction.h"
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

StalGiantEnemyReaction::StalGiantEnemyReaction(const InitArg& arg) : ForestGiantReaction(arg) {}

StalGiantEnemyReaction::~StalGiantEnemyReaction() = default;

bool StalGiantEnemyReaction::init_(sead::Heap* heap) {
    return ForestGiantReaction::init_(heap);
}

void StalGiantEnemyReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    ForestGiantReaction::enter_(params);
}

void StalGiantEnemyReaction::leave_() {
    ForestGiantReaction::leave_();
}

void StalGiantEnemyReaction::loadParams_() {
    ForestGiantReaction::loadParams_();
}

void StalGiantEnemyReaction::changeToBlownOff(ksys::act::ai::InlineParamPack* params) {
    notifyLinkedPlayerOfEnemyDownMaybe(mActor);
    changeChild("ふっとび", params);
}

void StalGiantEnemyReaction::changeToCollapse(ksys::act::ai::InlineParamPack* params) {
    changeToBlownOff(params);
}

bool StalGiantEnemyReaction::isDead() {
    if (isCurrentChild("ふっとび")) {
        auto* child = getCurrentChild();
        if (!child->isFinished() && !child->isFailed()) {
            if (const auto* life = mActor->getLife(); life && *life <= 0)
                return true;
        }
    }
    return ForestGiantReaction::isDead();
}

}  // namespace uking::ai
