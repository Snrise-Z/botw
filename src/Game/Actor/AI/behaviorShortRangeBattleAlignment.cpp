#include "Game/Actor/AI/behaviorShortRangeBattleAlignment.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actBoneControlSpine.h"

namespace uking::behavior {

ShortRangeBattleAlignment::ShortRangeBattleAlignment(const InitArg& arg) : Behavior(arg) {}

void ShortRangeBattleAlignment::enter() {
    if (auto* spine = ksys::act::getBoneControlSpine(mActor)) {
        spine->beginShortRangeAlignment();
        spine->setShortRangeAlignmentMode(*mMode);
    }
}

void ShortRangeBattleAlignment::calc() {
    const auto pos = *uking::ai::getEnemyTargetPos(mActor);
    const auto attention = *uking::ai::getEnemyTargetAttentionPos(mActor);
    auto look_at = (pos + attention) * 0.5f;
    look_at.y += *mOffsetY;
    if (auto* spine = ksys::act::getBoneControlSpine(mActor))
        spine->setLookAtPos(look_at);
}

void ShortRangeBattleAlignment::leave() {
    if (auto* spine = ksys::act::getBoneControlSpine(mActor))
        spine->endShortRangeAlignment();
}

void ShortRangeBattleAlignment::loadParams() {
    getS32(&mMode, "Mode");
    getF32(&mOffsetY, "OffsetY");
}

}  // namespace uking::behavior
