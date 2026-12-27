#include "Game/Actor/AI/behaviorNavMeshNonAvoidPlayer.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::behavior {

NavMeshNonAvoidPlayer::NavMeshNonAvoidPlayer(const InitArg& arg) : Behavior(arg) {}

NavMeshNonAvoidPlayer::~NavMeshNonAvoidPlayer() = default;

bool NavMeshNonAvoidPlayer::init_(sead::Heap* heap) {
    return Behavior::init_(heap);
}

void NavMeshNonAvoidPlayer::enter() {
    auto* nav = mActor->getNavMeshCharacter();
    if (!nav)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    if (auto* target = accessor.getNavMeshCharacter())
        mNavMeshTargetIdx = nav->addTarget(target);
}

void NavMeshNonAvoidPlayer::calc() {
    Behavior::calc();
}

void NavMeshNonAvoidPlayer::leave() {
    if (auto* nav = mActor->getNavMeshCharacter())
        nav->removeLastTarget(mNavMeshTargetIdx);
}

void NavMeshNonAvoidPlayer::loadParams() {
    Behavior::loadParams();
}

}  // namespace uking::behavior
