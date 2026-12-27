#include "Game/Actor/AI/behaviorOctarockHideHPGage.h"

#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

OctarockHideHPGage::OctarockHideHPGage(const InitArg& arg) : Behavior(arg) {}

OctarockHideHPGage::~OctarockHideHPGage() = default;

void OctarockHideHPGage::leave() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->mLifeGageState = 0;
}

void OctarockHideHPGage::loadParams() {
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

}  // namespace uking::behavior
