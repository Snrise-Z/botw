#include "Game/Actor/AI/behaviorPlayerHoldNoise.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"

namespace uking::behavior {

PlayerHoldNoise::PlayerHoldNoise(const InitArg& arg) : Behavior(arg) {}

void PlayerHoldNoise::enter() {}

void PlayerHoldNoise::calc() {
    f32 noise = *mNoiseValue;
    if (auto* player = sead::DynamicCast<uking::act::PlayerBase>(mActor))
        noise *= player->getNoiseRate();
    uking::ai::emitNoise(noise, mActor, true, false);
}

void PlayerHoldNoise::leave() {
    uking::ai::emitNoise(0.0f, mActor, true, false);
}

void PlayerHoldNoise::loadParams() {
    getF32(&mNoiseValue, "NoiseValue");
}

}  // namespace uking::behavior
