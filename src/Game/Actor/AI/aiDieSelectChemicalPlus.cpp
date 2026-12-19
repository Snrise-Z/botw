#include "Game/Actor/AI/aiDieSelectChemicalPlus.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

DieSelectChemicalPlus::DieSelectChemicalPlus(const InitArg& arg) : DieSelect(arg) {}

DieSelectChemicalPlus::~DieSelectChemicalPlus() = default;

bool DieSelectChemicalPlus::init_(sead::Heap* heap) {
    return DieSelect::init_(heap);
}

void DieSelectChemicalPlus::enter_(ksys::act::ai::InlineParamPack* params) {
    DieSelect::enter_(params);
}

void DieSelectChemicalPlus::leave_() {
    DieSelect::leave_();
}

void DieSelectChemicalPlus::loadParams_() {
    DieSelect::loadParams_();
}

void DieSelectChemicalPlus::changeToDieState(s32 reaction_type, s32 damage_type, bool sp_hit,
                                             bool silent_kill) {
    switch (damage_type) {
    case 3: {
        *mActor->getLife() = 0;
        auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
        if (damage_mgr && damage_mgr->checkDamageFlags(0xc))
            changeChild("凍特効死");
        else
            changeChild("凍死");
        break;
    }
    case 4:
        *mActor->getLife() = 0;
        changeChild("感電死");
        break;
    case 0x12: {
        *mActor->getLife() = 0;
        auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
        if (damage_mgr && damage_mgr->checkDamageFlags(0xc))
            changeChild("焼特効死");
        else
            changeChild("焼死");
        break;
    }
    case -1:
    case 0:
    case 1:
    case 2:
    case 5:
    case 0x1d:
    case 0x1e:
    case 0x1f:
        switch (reaction_type) {
        case 9:
        case 0x13: {
            *mActor->getLife() = 0;
            auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
            if (damage_mgr && damage_mgr->checkDamageFlags(0xc))
                changeChild("焼特効死");
            else
                changeChild("焼死");
            break;
        }
        case 0xa: {
            *mActor->getLife() = 0;
            auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
            if (damage_mgr && damage_mgr->checkDamageFlags(0xc))
                changeChild("凍特効死");
            else
                changeChild("凍死");
            break;
        }
        case 0xb:
            *mActor->getLife() = 0;
            changeChild("感電死");
            break;
        default:
            DieSelect::changeToDieState(reaction_type, damage_type, sp_hit, silent_kill);
            break;
        }
        break;
    default:
        DieSelect::changeToDieState(reaction_type, damage_type, sp_hit, silent_kill);
        break;
    }
}

void DieSelectChemicalPlus::calc_() {
    DieSelect::calc_();
}

}  // namespace uking::ai
