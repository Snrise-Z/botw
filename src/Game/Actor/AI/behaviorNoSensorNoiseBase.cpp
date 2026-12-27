#include "Game/Actor/AI/behaviorNoSensorNoiseBase.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::behavior {

NoSensorNoiseBase::NoSensorNoiseBase(const InitArg& arg) : Behavior(arg) {}

void NoSensorNoiseBase::loadParams() {
    getF32(&mNoiseValue, "NoiseValue");
    getBool(&mIsShock, "IsShock");
}

void NoSensorNoiseBase::enter() {
    disableNoise();
}

void NoSensorNoiseBase::calc() {
    if (!mNoiseEnabled)
        return;

    auto* actor = mActor;
    const f32 noise = getNoiseLevel();
    uking::ai::emitNoise(noise, actor, true, *mIsShock);
}

void NoSensorNoiseBase::leave() {
    disableNoise();
}

void NoSensorNoiseBase::disableNoise() {
    mNoiseEnabled = false;
}

void NoSensorNoiseBase::enableNoise() {
    mNoiseEnabled = true;
}

}  // namespace uking::behavior
