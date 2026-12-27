#include "Game/Actor/AI/behaviorHorseNoise.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

// NON_MATCHING: Clang clears the nine parameter pointers with a normal memset call rather
// than tail-calling memset after restoring the saved registers.
HorseNoise::HorseNoise(const InitArg& arg) : Behavior(arg) {}

HorseNoise::~HorseNoise() = default;

bool HorseNoise::init_(sead::Heap* heap) {
    return true;
}

void HorseNoise::enter() {}

// NON_MATCHING: Clang switches on the selected gear directly. The original spills the gear
// to the stack and reloads it before the switch.
void HorseNoise::calc() {
    auto* rideable = mActor->getRideable();
    if (!rideable)
        return;

    const auto& as = rideable->mASController;
    const auto gear = as.mRequestedGear == 0 ? as.mCurrentGear : as.mRequestedGear;
    f32 noise = 0.0f;
    switch (gear) {
    case 0:
        noise = *mNoiseWait;
        break;
    case 1:
        noise = *mNoiseGear1;
        break;
    case 2:
        noise = *mNoiseGear2;
        break;
    case 3:
        noise = *mNoiseGear3;
        break;
    case 4:
        noise = *mNoiseGearTop;
        break;
    }

    const auto& name = mActor->getASList()->getCurrentASName(0, 0);
    if (name == uking::act::cASNameRideableCourbette ||
        name == uking::act::cASNameRideableCourbetteForRodeo) {
        noise = sead::Mathf::max(noise, *mNoiseCourbette);
    } else if (name == uking::act::cASNameRideableDamage) {
        noise = sead::Mathf::max(noise, *mNoiseDamage);
    } else if (name == uking::act::cASNameRideableMoveShift) {
        noise = sead::Mathf::max(noise, *mNoiseMoveShift);
    } else if (name == uking::act::cASNameRideableMoveBack) {
        noise = sead::Mathf::max(noise, *mNoiseMoveBack);
    }
    uking::ai::emitNoise(noise, mActor, true, false);
}

void HorseNoise::leave() {}

void HorseNoise::loadParams() {
    getF32(&mNoiseWait, "NoiseWait");
    getF32(&mNoiseCourbette, "NoiseCourbette");
    getF32(&mNoiseDamage, "NoiseDamage");
    getF32(&mNoiseMoveShift, "NoiseMoveShift");
    getF32(&mNoiseMoveBack, "NoiseMoveBack");
    getF32(&mNoiseGear1, "NoiseGear1");
    getF32(&mNoiseGear2, "NoiseGear2");
    getF32(&mNoiseGear3, "NoiseGear3");
    getF32(&mNoiseGearTop, "NoiseGearTop");
}

}  // namespace uking::behavior
