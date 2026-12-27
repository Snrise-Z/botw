#include "Game/Actor/AI/behaviorPlayerMoveNoise.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"

namespace uking::behavior {

PlayerMoveNoise::PlayerMoveNoise(const InitArg& arg) : Behavior(arg) {}

void PlayerMoveNoise::enter() {}

// NON_MATCHING: Clang loads z before squaring x and swaps the registers holding x and z.
// The order of the floating-point operations is unchanged.
void PlayerMoveNoise::calc() {
    const bool use_vec3 = *mIsVec3;
    const auto& velocity = mActor->getVelocity();
    const f32 speed =
        use_vec3 ? velocity.length() : sead::Vector2f(velocity.x, velocity.z).length();
    f32 noise = speed / *mMaxSpeed * *mNoiseValue;
    if (auto* player = sead::DynamicCast<uking::act::PlayerBase>(mActor)) {
        const f32 rate = player->getNoiseRate();
        noise *= rate / player->getStatusEffectSpeed();
    }
    if (noise > *mMaxNoise)
        noise = *mMaxNoise;
    uking::ai::emitNoise(noise, mActor, true, false);
}

void PlayerMoveNoise::leave() {
    uking::ai::emitNoise(0.0f, mActor, true, false);
}

void PlayerMoveNoise::loadParams() {
    getF32(&mNoiseValue, "NoiseValue");
    getF32(&mMaxSpeed, "MaxSpeed");
    getF32(&mMaxNoise, "MaxNoise");
    getBool(&mIsVec3, "IsVec3");
}

}  // namespace uking::behavior
