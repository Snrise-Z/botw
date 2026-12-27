#include "Game/Actor/AI/behaviorPlayerTriggerNoise.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"

namespace uking::behavior {

PlayerTriggerNoise::PlayerTriggerNoise(const InitArg& arg) : Behavior(arg) {}

void PlayerTriggerNoise::enter() {
    f32 noise = *mNoiseValue;
    if (auto* player = sead::DynamicCast<uking::act::PlayerBase>(mActor))
        noise *= player->getNoiseRate();
    uking::ai::emitNoise(noise, mActor, true, false);
    mFirstFrame = true;
}

void PlayerTriggerNoise::calc() {
    if (mFirstFrame)
        mFirstFrame = false;
    else
        uking::ai::emitNoise(0.0f, mActor, true, false);
}

void PlayerTriggerNoise::leave() {}

void PlayerTriggerNoise::loadParams() {
    getF32(&mNoiseValue, "NoiseValue");
}

}  // namespace uking::behavior
