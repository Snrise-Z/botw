#include "Game/Actor/AI/aiPointWindTagRoot.h"

#include "Game/Actor/Area/actArea.h"
#include "Game/Actor/Area/actAreaActor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ai {

PointWindTagRoot::PointWindTagRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PointWindTagRoot::~PointWindTagRoot() = default;

bool PointWindTagRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PointWindTagRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (sead::IsDerivedFrom<uking::act::Area>(actor))
        actor->refreshState();
}

// NON_MATCHING: the compiler merges the two identical checkBasicSig() calls (one on each side
// of the area-actor test) into a single call placed before the branch and drops the original's
// redundant null re-check of the actor; the executed logic is identical and the remaining
// differences are register allocation and block layout.
void PointWindTagRoot::calc_() {
    if (!sead::IsDerivedFrom<uking::act::Area>(mActor)) {
        mActor->checkBasicSig();
        ksys::world::Manager::instance()->resetManualWind();
        return;
    }

    const bool reverse = mActor->checkBasicSig();

    ksys::act::ActorLinkConstDataAccess accessor;
    accessor.acquire(mActor);
    auto* info = uking::act::AreaActor::getCollisionInfoMaybe(accessor);
    mActor->refreshState();

    bool changed = false;
    if (info && !info->getCollidingBodies().isEmpty()) {
        auto& bodies = info->getCollidingBodies();
        auto* colliding = bodies.front();

        info->lock();
        for (; colliding; colliding = bodies.next(colliding)) {
            auto* body = colliding->bodies[1];
            if (!body)
                continue;

            auto* tag = body->getUserTag();
            if (!tag || !sead::IsDerivedFrom<ksys::act::PhysicsUserTag>(tag))
                continue;

            bool is_player = false;
            {
                ksys::act::ActorLinkConstDataAccess tag_accessor;
                static_cast<ksys::act::PhysicsUserTag*>(tag)->acquireActor(&tag_accessor);
                is_player = ksys::act::isPlayerProfile(tag_accessor);
            }
            if (!is_player)
                continue;

            changed = true;

            int direction = *mDirection_m;
            if (reverse) {
                if (direction + 4 > 7)
                    direction -= 4;
                else
                    direction += 4;
            }
            ksys::world::Manager::instance()->changeWind(direction, true, *mWindSpeed_m);
        }
        info->unlock();
    }

    if (!changed)
        ksys::world::Manager::instance()->resetManualWind();
}

void PointWindTagRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PointWindTagRoot::loadParams_() {
    getMapUnitParam(&mDirection_m, "Direction");
    getMapUnitParam(&mWindSpeed_m, "WindSpeed");
    getMapUnitParam(&mShape_m, "Shape");
}

}  // namespace uking::ai
