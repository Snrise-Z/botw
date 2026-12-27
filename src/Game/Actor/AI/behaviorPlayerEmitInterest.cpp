#include "Game/Actor/AI/behaviorPlayerEmitInterest.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"

namespace uking::behavior {

PlayerEmitInterest::PlayerEmitInterest(const InitArg& arg) : Behavior(arg) {}

PlayerEmitInterest::~PlayerEmitInterest() = default;

bool PlayerEmitInterest::init_(sead::Heap* heap) {
    return true;
}

void PlayerEmitInterest::enter() {}

void PlayerEmitInterest::calc() {
    auto* player = sead::DynamicCast<uking::act::PlayerBase>(mActor);
    if (!player)
        return;

    auto* holder = mActor->getAwarenessSourceHolder();
    constexpr u32 Naked = 1 << 6;
    if (player->mPlayerFlags & Naked)
        holder->emitInterest(*mLevelNaked, *mIsTargetNPC);
    else
        holder->emitInterest(*mLevelBase, *mIsTargetNPC);
}

void PlayerEmitInterest::leave() {}

void PlayerEmitInterest::loadParams() {
    getS32(&mLevelBase, "LevelBase");
    getS32(&mLevelNaked, "LevelNaked");
    getBool(&mIsTargetNPC, "IsTargetNPC");
}

}  // namespace uking::behavior
