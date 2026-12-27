#include "Game/Actor/AI/behaviorNoSensorWaterInNoise.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

NoSensorWaterInNoise::NoSensorWaterInNoise(const InitArg& arg) : NoSensorNoiseBase(arg) {}

void NoSensorWaterInNoise::enter() {
    mWasInWater = false;
}

// NON_MATCHING: The original normalizes the water state with a comparison against zero.
// Clang stores the bool returned by Atomic<bool>::load directly for the next frame.
void NoSensorWaterInNoise::calc() {
    // A transition into water schedules one emission for the following frame.
    NoSensorNoiseBase::calc();
    const bool in_water = mActor->getInWater().load();
    if (in_water && !mWasInWater)
        enableNoise();
    else
        disableNoise();
    mWasInWater = in_water;
}

}  // namespace uking::behavior
