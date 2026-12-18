#include "Game/Actor/Action/actionAirOctaWoodBridge.h"

#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsConstraints.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

AirOctaWoodBridge::AirOctaWoodBridge(const InitArg& arg)
    : ksys::act::ai::Action(arg), mUserTag(getActor()) {}

AirOctaWoodBridge::~AirOctaWoodBridge() {
    if (auto* body = mActor->getMainBody())
        body->setUserTag(&mActor->getPhysicsUserTag());
}

bool AirOctaWoodBridge::init_(sead::Heap* heap) {
    mActor->getDrawDistanceFlags().setBit(1);
    return true;
}

void AirOctaWoodBridge::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body = mActor->getMainBody()) {
        body->setUserTag(&mUserTag);
        body->clearIgnoreImpulses(true);
        body->clearImpulseAccumulationDisabled(true);
        body->setMaxImpulse(0.0f);
    }

    collectLinkedObjectProcs();
}

void AirOctaWoodBridge::leave_() {}

void AirOctaWoodBridge::loadParams_() {}

// NON_MATCHING: the element pointer and the allocated link use the opposite callee-saved
// registers; codegen only, the logic and the offsets are identical.
void AirOctaWoodBridge::collectLinkedObjectProcs() {
    auto* obj = mActor->getMapObject();
    if (!obj)
        return;

    auto* link_data = obj->getLinkData();
    if (!link_data)
        return;

    auto& links = link_data->mLinksCs.links;
    for (s32 i = 0; i < links.size(); ++i) {
        if (mLinks.links().isFull())
            return;

        auto& link = links[i];
        if (link.type < ksys::map::MapLinkDefType::FixedCs ||
            link.type > ksys::map::MapLinkDefType::RackAndPinionCs)
            continue;

        auto* proc_link = mLinks.alloc();
        if (!proc_link)
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        link.getObjectProcWithAccessor(accessor);
        if (accessor.hasProc())
            accessor.linkAcquire(proc_link);
    }
}

// NON_MATCHING: the compiler removes the magnitude of the linked actor's angular velocity
// because the value is not used; codegen only, the logic and the used values are identical.
void AirOctaWoodBridge::calc_() {
    if (mGaveWay)
        return;

    if (mTimer > 0.0f)
        mTimer -= ksys::VFR::instance()->getDeltaTime();

    if (mTimer > 0.0f)
        return;

    auto* body = mActor->getMainBody();
    if (!body)
        return;

    const sead::Vector3f velocity = body->getLinearVelocity();
    const f32 horizontal_speed =
        sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
    const f32 vertical_speed = body->getLinearVelocity().y;
    // The original reads the angular velocity as well, although the value is not used here.
    body->getAngularVelocity();

    f32 max_speed = 0.0f;
    auto& links = mLinks.links();
    for (s32 i = 0; i < links.size(); ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(links[i], &accessor))
            continue;

        const sead::Vector3f& linked_velocity = ksys::act::acc::getVelocity(accessor);
        const f32 linked_speed = sead::Mathf::sqrt(linked_velocity.x * linked_velocity.x +
                                                   linked_velocity.z * linked_velocity.z);
        ksys::act::acc::getVelocity(accessor);
        const sead::Vector3f& linked_ang_velocity = ksys::act::acc::getAngularVelocity(accessor);
        const f32 linked_ang_speed =
            sead::Mathf::sqrt(linked_ang_velocity.x * linked_ang_velocity.x +
                              linked_ang_velocity.y * linked_ang_velocity.y +
                              linked_ang_velocity.z * linked_ang_velocity.z);
        // The original also evaluates the angular speed, even though only the linear speed is used
        // for the maximum. The compiler drops it; see the NON_MATCHING note above.
        static_cast<void>(linked_ang_speed);
        max_speed = sead::Mathf::max(linked_speed, max_speed);
    }

    const bool should_give_way = horizontal_speed >= 1.1f || mUserTag.mImpulse >= 1000.0f ||
                                 sead::Mathf::abs(vertical_speed) >= 2.5f || max_speed >= 0.05f;
    if (!should_give_way) {
        auto* dynamic_actor = sead::DynamicCast<uking::act::DynamicActor>(mActor);
        if (!dynamic_actor || dynamic_actor->mAttachedActorCount == 0)
            return;
    }

    mActor->getConstraints().disable();
    mGaveWay = true;
}

}  // namespace uking::action
