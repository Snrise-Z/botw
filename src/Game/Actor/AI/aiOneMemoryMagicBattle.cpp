#include "Game/Actor/AI/aiOneMemoryMagicBattle.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::ai {

OneMemoryMagicBattle::OneMemoryMagicBattle(const InitArg& arg) : MagicBattle(arg) {}

OneMemoryMagicBattle::~OneMemoryMagicBattle() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const auto& key = mMemoryPartsName_s;
        ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), key);
    }
}

bool OneMemoryMagicBattle::init_(sead::Heap* heap) {
    if (!MagicBattle::init_(heap))
        return false;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const auto& key = mMemoryPartsName_s;
        ksys::act::addActorPartsActorRef(enemy->getPartsActorList(), key, heap);
    }
    return true;
}

void OneMemoryMagicBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    MagicBattle::enter_(params);
}

void OneMemoryMagicBattle::calc_() {
    MagicBattle::calc_();
    getCurrentChild()->isChangeable();
}

void OneMemoryMagicBattle::leave_() {
    MagicBattle::leave_();
}

void OneMemoryMagicBattle::loadParams_() {
    MagicBattle::loadParams_();
    getStaticParam(&mMemoryPartsName_s, "MemoryPartsName");
}

bool OneMemoryMagicBattle::canChangeToMagicAttack() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const auto& key = mMemoryPartsName_s;
        const auto& part = ksys::act::getActorPartsActor(enemy->getPartsActorList(), key);
        if (part.hasProcInCalcState())
            return false;
    }
    return MagicBattle::canChangeToMagicAttack();
}

}  // namespace uking::ai
