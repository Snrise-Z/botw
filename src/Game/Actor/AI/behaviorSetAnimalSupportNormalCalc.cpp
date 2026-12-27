#include "Game/Actor/AI/behaviorSetAnimalSupportNormalCalc.h"

#include "Game/Actor/actAnimalSupportNormalCalculator.h"
#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

SetAnimalSupportNormalCalc::SetAnimalSupportNormalCalc(const InitArg& arg) : Behavior(arg) {}

SetAnimalSupportNormalCalc::~SetAnimalSupportNormalCalc() = default;

bool SetAnimalSupportNormalCalc::init_(sead::Heap* heap) {
    return Behavior::init_(heap);
}

void SetAnimalSupportNormalCalc::enter() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return;
    auto* calculator = enemy->getAnimalSupportNormalCalculator();
    if (!calculator)
        return;

    act::AnimalSupportNormalCalculator::Params params;
    params.posteriorLimbOffset = *mPosteriorLimbOffset;
    params.rayCastLength = *mRayCastLength;
    params.priorLimbOffset = *mPriorLimbOffset;
    params.priorRayCastLength = *mPriorRayCastLength;
    act::setAnimalSupportNormalCalcParams(calculator, params);
    calculator->enable();
}

void SetAnimalSupportNormalCalc::calc() {}

void SetAnimalSupportNormalCalc::leave() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        if (auto* calculator = enemy->getAnimalSupportNormalCalculator())
            calculator->disable();
    }
}

void SetAnimalSupportNormalCalc::loadParams() {
    getF32(&mRayCastLength, "RayCastLength");
    getF32(&mPriorRayCastLength, "PriorRayCastLength");
    getVec3Static(&mPosteriorLimbOffset, "PosteriorLimbOffset");
    getVec3Static(&mPriorLimbOffset, "PriorLimbOffset");
}

}  // namespace uking::behavior
