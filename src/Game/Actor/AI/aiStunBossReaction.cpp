#include "Game/Actor/AI/aiStunBossReaction.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

StunBossReaction::StunBossReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

StunBossReaction::~StunBossReaction() = default;

bool StunBossReaction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StunBossReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (const auto* life = mActor->getLife(); life && *life <= 0) {
        uking::act::disableAttClientsAndTgtBodyContact(mActor);
        changeChild("死亡", params);
        return;
    }

    auto* mgr = uking::act::getDamageMgrDerived(mActor);
    if (!mgr) {
        changeChild("ダメージ", params);
        return;
    }
    if (mgr->checkDamageFlags(1)) {
        changeChild("特効", params);
        return;
    }

    switch (mgr->getDamageType()) {
    case 5:
    case 15:
    case 17:
        changeChild("ダメージ", params);
        break;
    case 11:
    case 12:
    case 13:
        changeChild("ガード", params);
        break;
    default:
        changeChild("スタン", params);
        break;
    }
}

void StunBossReaction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void StunBossReaction::loadParams_() {}

bool StunBossReaction::isChangeable() const {
    return false;
}

}  // namespace uking::ai
