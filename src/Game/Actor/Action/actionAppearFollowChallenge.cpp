#include "Game/Actor/Action/actionAppearFollowChallenge.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

AppearFollowChallenge::AppearFollowChallenge(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AppearFollowChallenge::~AppearFollowChallenge() = default;

bool AppearFollowChallenge::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AppearFollowChallenge::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void AppearFollowChallenge::leave_() {
    ksys::act::ai::Action::leave_();
}

void AppearFollowChallenge::loadParams_() {
    getMapUnitParam(&mGimmickTimeLimit_m, "GimmickTimeLimit");
    getMapUnitParam(&mIsBillboard_m, "IsBillboard");
}

void AppearFollowChallenge::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: the compiler lays out the early-return and unlock blocks differently and keeps
// the result in a different temporary across the unlock call; the logic and calls are identical.
bool isPlayerInPlayerSensor(ksys::act::ai::Action* action) {
    auto* physics = action->getActor()->getPhysics();
    if (!physics)
        return false;

    auto* body_group = physics->findBodyGroupByName(uking::act::getStr_GeneralSensor());
    if (!body_group)
        return false;

    auto* body = body_group->findBodyByHavokName("PlayerSensor");
    if (!body)
        return false;

    auto* info = body->getCollisionInfo();
    if (!info || info->getCollidingBodies().isEmpty())
        return false;

    auto& bodies = info->getCollidingBodies();
    auto* colliding = bodies.front();
    info->lock();
    for (; colliding; colliding = bodies.next(colliding)) {
        auto* tag = colliding->bodies[1]->getUserTag();
        if (!sead::IsDerivedFrom<ksys::act::PhysicsUserTag>(tag))
            continue;

        bool is_player = false;
        {
            ksys::act::ActorLinkConstDataAccess tag_accessor;
            static_cast<ksys::act::PhysicsUserTag*>(tag)->acquireActor(&tag_accessor);
            is_player = tag_accessor.isPlayerProfile();
        }
        if (is_player) {
            info->unlock();
            return true;
        }
    }
    info->unlock();
    return false;
}

}  // namespace uking::action
