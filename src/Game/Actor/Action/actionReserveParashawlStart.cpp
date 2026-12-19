#include "Game/Actor/Action/actionReserveParashawlStart.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

ReserveParashawlStart::ReserveParashawlStart(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ReserveParashawlStart::~ReserveParashawlStart() = default;

bool ReserveParashawlStart::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ReserveParashawlStart::oneShot_() {
    bool is_reserved = false;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        is_reserved = act::PlayerBase::reserveParashawlStart(accessor);
    }

    // The action only finishes once the parashawl has been freed, so a successful reservation
    // means the action is not finished yet.
    return !is_reserved;
}

void ReserveParashawlStart::loadParams_() {}

}  // namespace uking::action
