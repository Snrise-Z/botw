#include "Game/Actor/Action/actionDemoFindPlayer.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

DemoFindPlayer::DemoFindPlayer(const InitArg& arg) : TimeredASPlay(arg) {}

DemoFindPlayer::~DemoFindPlayer() = default;

void DemoFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    TimeredASPlay::enter_(params);
    uking::ai::setEnemyTarget(mActor, &uking::act::PlayerInfo::getSomeProcLink(), nullptr, nullptr);
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
}

void DemoFindPlayer::loadParams_() {
    TimeredASPlay::loadParams_();
}

}  // namespace uking::action
