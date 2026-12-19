#include "Game/Actor/AI/aiDieSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

static bool isDeathDamageType(s32 damage_type) {
    switch (damage_type) {
    case 0x1:
    case 0x2:
    case 0x5:
    case 0x9:
    case 0xa:
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x11:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x1b:
    case 0x1e:
    case 0x1f:
        return true;
    default:
        return false;
    }
}

DieSelect::DieSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DieSelect::~DieSelect() = default;

bool DieSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DieSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::Actor* actor = mActor;

    auto& flags = actor->getActorFlags2();
    flags.reset(ksys::act::Actor::ActorFlag2::IsAlert);
    flags.reset(ksys::act::Actor::ActorFlag2::IsAware);

    s32 damage_type = -1;
    s32 reaction_type = -1;
    bool sp_hit = false;
    bool silent_kill = false;

    if (auto* damage_mgr = uking::act::getDamageMgrDerived(actor)) {
        damage_type = damage_mgr->getDamageType();
        reaction_type = damage_mgr->getReactionType();
        sp_hit = damage_mgr->checkDamageFlags(1);
        silent_kill = damage_mgr->checkDamageFlags(0xa);
    }

    changeToDieState(reaction_type, damage_type, sp_hit, silent_kill);
}

void DieSelect::changeToDieState(s32 reaction_type, s32 damage_type, bool sp_hit,
                                 bool silent_kill) {
    if (damage_type == 0x22) {
        changeChild("消滅");
    } else if (silent_kill) {
        *mActor->getLife() = 0;
        changeChild("被暗殺");
    } else if (sp_hit) {
        *mActor->getLife() = 0;
        changeChild("被特効");
    } else if (damage_type == 0x20) {
        changeChild("溺死");
    } else if (uking::act::isFallDamageType(damage_type)) {
        *mActor->getLife() = 0;
        changeChild("落下死");
    } else if (reaction_type == 0x16 && damage_type == 0x1d) {
        changeChild("濡死");
    } else {
        const bool is_death_damage_type = isDeathDamageType(damage_type);

        *mActor->getLife() = 0;

        if (damage_type == 0x17 || is_death_damage_type)
            changeChild("死亡");
        else
            changeChild("自然死");
    }
}

void DieSelect::prepareDrop() {}

void DieSelect::calc_() {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return;

    prepareDrop();
    callDeleteAndCreateDropAndEmit(mActor, 0);
    setFinished();
}

void DieSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DieSelect::loadParams_() {}

bool DieSelect::isChangeable() const {
    return false;
}

bool DieSelect::isDrownDamage(s32 reaction_type, s32 damage_type) const {
    return reaction_type == 0x16 && damage_type == 0x1d;
}

}  // namespace uking::ai
