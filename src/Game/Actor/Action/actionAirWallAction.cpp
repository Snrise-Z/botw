#include "Game/Actor/Action/actionAirWallAction.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/Area/actAirWall.h"
#include "Game/Actor/Area/actAreaActor.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::action {

AirWallAction::AirWallAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

// NON_MATCHING: codegen only. The results of the ownership checks are accumulated as plain boolean
// values by the original while this build widens and narrows them when combining them; the repeat
// of the checks after the collision body loop is folded away; the contact point loop is guarded
// the other way round (the original compares the begin iterator with the point count first and
// only constructs the end iterator afterwards, this build constructs both up front); and the
// register allocation and stack slot layout differ. The logic is identical.
void AirWallAction::calc_() {
    if (!sead::IsDerivedFrom<uking::act::AirWall>(mActor))
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    accessor.acquire(mActor);

    if (auto* info = uking::act::AreaActor::getCollisionInfoMaybe(accessor)) {
        auto& bodies = info->getCollidingBodies();
        if (!bodies.isEmpty()) {
            bool owned = false;
            auto* body = bodies.front();
            info->lock();
            while (body != nullptr) {
                owned |= isBodyOwnedByPlayerOrMount(nullptr, body->bodies[1]);
                if (owned)
                    break;
                body = bodies.next(body);
            }
            info->unlock();
            if (owned) {
                uking::ui::showInfoOverlay(46);
                return;
            }
        }
    }

    auto* points = uking::act::AreaActor::getContactPointInfoMaybe(accessor);
    bool owned = false;
    if (points->getNumContactPoints() != 0) {
        for (auto it = points->begin(); it != points->end(); ++it) {
            const bool is_owned = isBodyOwnedByPlayerOrMount(nullptr, (*it)->body_b);
            owned |= is_owned;
            if (is_owned)
                break;
        }
    }
    if (owned)
        uking::ui::showInfoOverlay(46);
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
