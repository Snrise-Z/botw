#include "Game/Actor/AI/behaviorNoSensorHoldNoise.h"

namespace uking::behavior {

NoSensorHoldNoise::NoSensorHoldNoise(const InitArg& arg) : NoSensorNoiseBase(arg) {}

void NoSensorHoldNoise::enter() {
    enableNoise();
}

}  // namespace uking::behavior
