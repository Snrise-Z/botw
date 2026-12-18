#include "Game/Actor/Action/actionAirWallAction.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

AirWallAction::AirWallAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void AirWallAction::calc_() {
    ksys::act::ai::Action::calc_();
}

bool isBodyOwnedByPlayerOrMount(ksys::act::ActorLinkConstDataAccess*, ksys::phys::RigidBody* body) {
    if (!body)
        return false;

    auto* tag = body->getUserTag();
    if (!sead::IsDerivedFrom<ksys::act::PhysicsUserTag>(tag))
        return false;

    ksys::act::ActorLinkConstDataAccess body_accessor;
    static_cast<ksys::act::PhysicsUserTag*>(tag)->acquireActor(&body_accessor);
    if (!body_accessor.hasProc())
        return false;
    if (body_accessor.isPlayerProfile())
        return true;

    auto* info = uking::act::PlayerInfo::instance();
    if (!info)
        return false;

    ksys::act::ActorLinkConstDataAccess player_accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &player_accessor);
    if (uking::act::PlayerBase::isRidingHorse(player_accessor)) {
        ksys::act::ActorLinkConstDataAccess horse_accessor;
        ksys::act::acquireActor(&info->getHorseLink(), &horse_accessor);
        if (body_accessor.hasProc(horse_accessor))
            return true;
    }

    if (uking::act::PlayerBase::isRidingSandSeal(player_accessor)) {
        ksys::act::ActorLinkConstDataAccess seal_accessor;
        uking::act::PlayerBase::getSandSealActor(player_accessor, &seal_accessor);
        if (body_accessor.hasProc(seal_accessor))
            return true;
    }
    return false;
}

}  // namespace uking::action
