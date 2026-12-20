#include "Game/Actor/AI/aiAttackHitCheck.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

AttackHitCheck::AttackHitCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AttackHitCheck::~AttackHitCheck() = default;

bool AttackHitCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AttackHitCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("オフ");
    mFlags.set(Flag::Changeable);
}

void AttackHitCheck::calc_() {
    auto* actor = getActor();
    if (!uking::act::hasSensorAttackInfo(actor))
        return;

    s32 damage = -1;
    s32 reaction_type = -1;
    if (auto* dmg_mgr = uking::act::getDamageMgrDerived(actor)) {
        damage = dmg_mgr->getDamage();
        reaction_type = dmg_mgr->getReactionType();
    }

    switch (*mAtkType_s) {
    case 0:
        if (damage < 1)
            return;
        if (reaction_type != 4)
            return;
        break;
    case 1:
        break;
    default:
        return;
    }

    if (!isCurrentChild("オン"))
        changeChild("オン");
}

void AttackHitCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AttackHitCheck::loadParams_() {
    getStaticParam(&mAtkType_s, "AtkType");
}

}  // namespace uking::ai
