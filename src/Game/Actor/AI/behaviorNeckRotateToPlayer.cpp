#include "Game/Actor/AI/behaviorNeckRotateToPlayer.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::behavior {

NeckRotateToPlayer::NeckRotateToPlayer(const InitArg& arg) : NeckControlBase(arg) {}

NeckRotateToPlayer::~NeckRotateToPlayer() = default;

bool NeckRotateToPlayer::init_(sead::Heap* heap) {
    return NeckControlBase::init_(heap);
}

void NeckRotateToPlayer::enter() {
    NeckControlBase::enter();
}

void NeckRotateToPlayer::calc() {
    NeckControlBase::calc();
}

void NeckRotateToPlayer::leave() {
    NeckControlBase::leave();
}

void NeckRotateToPlayer::calcLookAtPos(sead::Vector3f* pos) const {
    ksys::act::ActorLinkConstDataAccess player;
    uking::act::PlayerInfo::getPlayerMaybe(&player);
    pos->set(*ksys::act::acc::getPosition2(player));
}

void NeckRotateToPlayer::loadParams() {
    NeckControlBase::loadParams();
}

}  // namespace uking::behavior
