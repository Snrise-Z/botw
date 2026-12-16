#include "Game/Actor/Action/actionForbidComeback.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

ForbidComeback::ForbidComeback(const InitArg& arg) : AreaActionBase(arg) {}

ForbidComeback::~ForbidComeback() = default;

bool ForbidComeback::init_(sead::Heap* heap) {
    return AreaActionBase::init_(heap);
}

void ForbidComeback::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void ForbidComeback::leave_() {
    AreaActionBase::leave_();
}

void ForbidComeback::loadParams_() {}

bool ForbidComeback::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    ksys::act::ActorLinkConstDataAccess player;
    player.acquireActor(*accessor);
    if (!player.isPlayerProfile())
        return false;

    auto* actor = getActor();
    uking::act::PlayerBase::forbidComebackMaybe(player);
    actor->requestUpdate();
    return true;
}

void ForbidComeback::calc_() {
    AreaActionBase::calc_();
}

}  // namespace uking::action
