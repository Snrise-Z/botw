#include "Game/Actor/Action/actionSetComebackPosition.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

SetComebackPosition::SetComebackPosition(const InitArg& arg) : AreaActionBase(arg) {}

SetComebackPosition::~SetComebackPosition() = default;

bool SetComebackPosition::init_(sead::Heap* heap) {
    return AreaActionBase::init_(heap);
}

void SetComebackPosition::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void SetComebackPosition::leave_() {
    AreaActionBase::leave_();
}

void SetComebackPosition::loadParams_() {
    getMapUnitParam(&mAngleY_m, "AngleY");
}

void SetComebackPosition::calc_() {
    AreaActionBase::calc_();
}

bool SetComebackPosition::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor->isPlayerProfile())
        return false;

    ksys::act::ActorLinkConstDataAccess player_accessor;
    player_accessor.acquireActor(*accessor);

    auto* actor = getActor();
    sead::Vector3f home_pos;
    actor->getHomePos(&home_pos);

    uking::act::PlayerBase::setRestartBuf(player_accessor, &home_pos, *mAngleY_m);
    actor->requestUpdate();
    return true;
}

}  // namespace uking::action
