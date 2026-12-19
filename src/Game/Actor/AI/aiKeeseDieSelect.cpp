#include "Game/Actor/AI/aiKeeseDieSelect.h"

#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

KeeseDieSelect::KeeseDieSelect(const InitArg& arg) : DieSelectChemShockPlus(arg) {}

KeeseDieSelect::~KeeseDieSelect() = default;

bool KeeseDieSelect::init_(sead::Heap* heap) {
    return DieSelectChemShockPlus::init_(heap);
}

void KeeseDieSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    DieSelectChemShockPlus::enter_(params);
}

void KeeseDieSelect::leave_() {
    DieSelectChemShockPlus::leave_();
}

void KeeseDieSelect::loadParams_() {
    DieSelectChemShockPlus::loadParams_();
}

void KeeseDieSelect::calc_() {
    DieSelectChemShockPlus::calc_();
}

// NON_MATCHING: the dot product of the gravity vector and the ground contact normal is computed
// in a different instruction order; the logic is identical.
void KeeseDieSelect::changeToDieState(s32 reaction_type, s32 damage_type, bool sp_hit,
                                      bool silent_kill) {
    if (silent_kill) {
        *mActor->getLife() = 0;
        changeChild("被暗殺");
        return;
    }

    if (isDrownDamage(reaction_type, damage_type)) {
        *mActor->getLife() = 0;
        changeChild("濡死");
        return;
    }

    switch (damage_type) {
    case 3:
    case 4:
    case 0x12:
        break;

    case 0x22:
        changeChild("消滅");
        return;

    case -1:
    case 0:
    case 1:
    case 2:
    case 5:
        if (static_cast<u32>(reaction_type - 9) < 3)
            break;
        [[fallthrough]];

    default:
        if (uking::act::isBgGroundHit(mActor, false)) {
            const auto* contact = uking::act::getOnGroundContactForActor(mActor, 0);
            sead::Vector3f gravity;
            uking::act::getActorGravity(&gravity, mActor);
            if (gravity.dot(contact->separatingNormal) > 0.0f) {
                changeChild("ぶら下がり死亡");
                return;
            }
        }
        break;
    }

    DieSelectChemShockPlus::changeToDieState(reaction_type, damage_type, sp_hit, false);
}

void KeeseDieSelect::prepareDrop() {
    sead::Vector3f pos = mActor->getMtx().getTranslation();
    pos.y += 0.15f;
    uking::act::setActorForceDropPos(mActor, &pos, &pos);
}

}  // namespace uking::ai
