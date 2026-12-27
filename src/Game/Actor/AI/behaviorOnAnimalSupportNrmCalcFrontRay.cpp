#include "Game/Actor/AI/behaviorOnAnimalSupportNrmCalcFrontRay.h"

#include "Game/Actor/actAnimalSupportNormalCalculator.h"
#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

OnAnimalSupportNrmCalcFrontRay::OnAnimalSupportNrmCalcFrontRay(const InitArg& arg)
    : Behavior(arg) {}

OnAnimalSupportNrmCalcFrontRay::~OnAnimalSupportNrmCalcFrontRay() = default;

bool OnAnimalSupportNrmCalcFrontRay::init_(sead::Heap* heap) {
    return Behavior::init_(heap);
}

void OnAnimalSupportNrmCalcFrontRay::enter() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        if (auto* calculator = enemy->getAnimalSupportNormalCalculator())
            calculator->enableFrontRay();
    }
}

void OnAnimalSupportNrmCalcFrontRay::calc() {}

void OnAnimalSupportNrmCalcFrontRay::leave() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        if (auto* calculator = enemy->getAnimalSupportNormalCalculator())
            calculator->disableFrontRay();
    }
}

void OnAnimalSupportNrmCalcFrontRay::loadParams() {}

}  // namespace uking::behavior
