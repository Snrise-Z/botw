#include "Game/Actor/Player/AI/aiPlayerItem.h"

#include "Game/Actor/Player/actPlayerBase.h"

namespace uking::ai {

PlayerItem::PlayerItem(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool PlayerItem::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PlayerItem::enter_(ksys::act::ai::InlineParamPack* params) {
    if (hasPendingChildChange()) {
        changeChild(mPendingChildIdx);
        return;
    }

    auto* player = static_cast<act::PlayerBase*>(mActor);
    if (player->mEquipmentTypeName == player->getEquipmentTypeName(5))
        changeChild("マグネットグローブ");
}

void PlayerItem::calc_() {
    if (handlePendingChildChange())
        return;

    auto* player = static_cast<act::PlayerBase*>(mActor);
    if (player->mEquipmentTypeName == player->getEquipmentTypeName(5) &&
        !isCurrentChild("マグネットグローブ"))
        changeChild("マグネットグローブ");
}

bool PlayerItem::isFinished() const {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return false;
    return true;
}

bool PlayerItem::isChangeable() const {
    return false;
}

void PlayerItem::loadParams_() {}

}  // namespace uking::ai
