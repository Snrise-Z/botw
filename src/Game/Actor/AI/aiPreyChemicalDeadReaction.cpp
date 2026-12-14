#include "Game/Actor/AI/aiPreyChemicalDeadReaction.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

PreyChemicalDeadReaction::PreyChemicalDeadReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PreyChemicalDeadReaction::~PreyChemicalDeadReaction() = default;

bool PreyChemicalDeadReaction::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool PreyChemicalDeadReaction::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool PreyChemicalDeadReaction::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool PreyChemicalDeadReaction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PreyChemicalDeadReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
    if (!damage_mgr) {
        changeChild("死亡");
        return;
    }

    auto change_to_reaction = [&](const char* name) {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "IsEnableThrowOffAttack", -1);
        changeChild(name, &pack);
    };

    // Pick the death reaction from the damage that killed the actor. Generic damage kinds fall
    // through to the reaction value (getReactionType).
    switch (damage_mgr->getDamageType()) {
    case 3:
        change_to_reaction("凍死");
        break;
    case 4:
        change_to_reaction("感電死");
        break;
    case 0x12:
        changeChild("焼死");
        break;
    case -1:
    case 0:
    case 1:
    case 2:
    case 5:
    case 0x1d:
    case 0x1e:
    case 0x1f:
        switch (damage_mgr->getReactionType()) {
        case 9:
            changeChild("焼死");
            break;
        case 0xa:
            change_to_reaction("凍死");
            break;
        case 0xb:
            change_to_reaction("感電死");
            break;
        default:
            changeChild("死亡");
            break;
        }
        break;
    default:
        changeChild("死亡");
        break;
    }
}

void PreyChemicalDeadReaction::calc_() {}

void PreyChemicalDeadReaction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PreyChemicalDeadReaction::loadParams_() {}

}  // namespace uking::ai
