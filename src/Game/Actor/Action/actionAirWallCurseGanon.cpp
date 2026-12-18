#include "Game/Actor/Action/actionAirWallCurseGanon.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

AirWallCurseGanon::AirWallCurseGanon(const InitArg& arg) : AirWallHorse(arg) {}

AirWallCurseGanon::~AirWallCurseGanon() {
    if (auto* physics = mActor->getPhysics()) {
        physics->assignSystemGroupHandler(physics->getSystemGroupHandler(0));
        physics->assignSystemGroupHandler(physics->getSystemGroupHandler(1));
    }
}

bool AirWallCurseGanon::init_(sead::Heap* heap) {
    return AirWallHorse::init_(heap);
}

// NON_MATCHING: codegen only. The loop that walks the rigid body sets and their bodies is rotated
// the other way round (the bounds checks sit at the bottom of the loop here instead of at the
// top), which also changes the register allocation; the logic is identical.
void AirWallCurseGanon::enter_(ksys::act::ai::InlineParamPack* params) {
    AirWallHorse::enter_(params);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&uking::act::PlayerInfo::getSomeProcLink(), &accessor);
    if (!accessor.hasProc())
        return;

    auto* handler = ksys::act::acc::getSystemGroupHandler(accessor, 0);
    if (!handler)
        return;

    auto* physics = mActor->getPhysics();
    if (!physics)
        return;

    physics->assignSystemGroupHandler(handler);

    // Exclude the wall's bodies from ray casts so that the player cannot target them.
    auto& sets = physics->getRigidBodySets();
    for (s32 i = 0; i < sets.size(); ++i) {
        auto* set = sets[i];
        if (!set)
            continue;

        auto& bodies = set->getRigidBodies();
        for (s32 j = 0; j < bodies.size(); ++j) {
            if (auto* body = bodies[j])
                body->setExcludeFromRayCasts();
        }
    }
}

void AirWallCurseGanon::leave_() {
    AirWallHorse::leave_();
}

void AirWallCurseGanon::loadParams_() {
    AirWallHorse::loadParams_();
}

void AirWallCurseGanon::calc_() {
    AirWallHorse::calc_();
}

}  // namespace uking::action
