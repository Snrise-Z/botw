#include "Game/Actor/Action/actionForceSetMtxFromPlayer.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

ForceSetMtxFromPlayer::ForceSetMtxFromPlayer(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForceSetMtxFromPlayer::~ForceSetMtxFromPlayer() = default;

bool ForceSetMtxFromPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForceSetMtxFromPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForceSetMtxFromPlayer::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForceSetMtxFromPlayer::loadParams_() {}

void ForceSetMtxFromPlayer::calc_() {
    auto* player_info = uking::act::PlayerInfo::instance();
    if (!player_info)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&player_info->getPlayerLink(), &accessor);
    if (!accessor.getProc())
        return;

    const sead::Matrix34f mtx = accessor.getActorMtx();
    mActor->setMtx(mtx, false, true);
}

}  // namespace uking::action
