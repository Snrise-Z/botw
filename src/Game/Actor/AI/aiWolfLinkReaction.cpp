#include "Game/Actor/AI/aiWolfLinkReaction.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWolfLink.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

WolfLinkReaction::WolfLinkReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WolfLinkReaction::~WolfLinkReaction() = default;

bool WolfLinkReaction::init_(sead::Heap* heap) {
    mWolfLink = sead::DynamicCast<act::WolfLink>(mActor);
    return true;
}

void WolfLinkReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    startReactionMaybe();
    mJustEntered = true;
}

void WolfLinkReaction::startReactionMaybe() {
    if (changeToDamageReaction())
        return;

    if (auto* damage_mgr = act::getDamageMgrDerived(mActor)) {
        damage_mgr->getReactionType();
        damage_mgr->getDamageType();
    }
    sead::FixedSafeString<128> msg;
    msg.format("%s：分岐条件が設定されていないリアクションです。", mActor->getName().cstr());
    setFailed();
    changeChild("小ダメージ");
}

// NON_MATCHING: The death and minor damage tests share different branches, and the counter flag
// test only loads its low byte.
bool WolfLinkReaction::changeToDamageReaction() {
    auto* actor = mActor;
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    auto* damage_mgr = static_cast<act::DamageMgr*>(act::getDamageMgrDerived(actor));
    if (!enemy || !damage_mgr) {
        setFailed();
        return false;
    }

    const s32 damage_type = damage_mgr->getDamageType();
    if (damage_type == 0x22) {
        changeChild("消滅");
        return true;
    }

    auto* life = mActor->getLife();
    if ((damage_type >= 0x1d && damage_type <= 0x21) || (life && *life < 1)) {
        changeChild("死亡");
    } else if (enemy->hasElementState(3)) {
        changeChild("凍結");
    } else if (enemy->hasElementState(4)) {
        changeChild("痺れ");
    } else if (!isCurrentChild("気絶") && enemy->mInterestTargetFlags.isOnBit(3)) {
        changeChild("気絶");
    } else {
        switch (damage_type) {
        case 0x12:
            changeChild("炎上");
            break;
        case 0x14:
            changeChild("突風");
            break;
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x1b:
            changeChild("大ダメージ");
            break;
        default:
            if ((damage_type < 0xf || damage_type > 0x18) && !damage_mgr->isCounterState())
                return false;
            if (isCurrentChild("小ダメージ") || damage_type == 0x10 || damage_type == 0x13)
                return false;
            changeChild("小ダメージ");
            break;
        }
    }
    return true;
}

void WolfLinkReaction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WolfLinkReaction::loadParams_() {}

}  // namespace uking::ai
